#include "KingSystem/Event/evtEventResource.h"
#include <heap/seadHeap.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <thread/seadThread.h>
#include "KingSystem/Event/evtActorBindings.h"
#include "KingSystem/Event/evtCameraSystem.h"
#include "KingSystem/Event/evtEventBgmInfo.h"
#include "KingSystem/Event/evtEventXlinkInfo.h"
#include "KingSystem/Event/evtInfoData.h"
#include "KingSystem/Event/evtResourceFlowchart.h"
#include "KingSystem/Event/evtResourceTimeline.h"
#include "KingSystem/Framework/frmLowPriorityRequest.h"
#include "KingSystem/Resource/Event/resDemoASLoader.h"
#include "KingSystem/Resource/Event/resResourceDemo.h"
#include "KingSystem/Resource/resLoadRequest.h"
#include "KingSystem/Resource/resResourceMgrTask.h"
#include "KingSystem/Resource/resTempResourceLoader.h"
#include "KingSystem/System/UIGlue.h"
#include "KingSystem/Utils/Byaml/Byaml.h"

namespace ksys::evt {

EventResource::EventResource(sead::Heap* heap) {
    mCameraSystem = nullptr;
    mHeap = heap;
    mFlowchart = nullptr;
    mTimeline = nullptr;
    mASLoader = nullptr;
    mModelRes = nullptr;
    mXlinkInfo = nullptr;
    mBgmInfo = nullptr;
    mActorBindings = new (heap) ActorBindings;
    mFlags.makeAllZero();
    mEventPackLoader = nullptr;
    mEventPackHandle = nullptr;
    mUsesHorseLayout = false;
    mExtraModelParsed = false;
}

bool EventResource::parseExtraModelRes(void*) {
    mExtraModelResHandle.parseResource(nullptr);
    if (mExtraModelResHandle.isSuccess())
        mModelRes = mExtraModelResHandle.getModelResource();
    mExtraModelParsed = true;
    return true;
}

EventResource::~EventResource() {
    if (mFlowchart)
        delete mFlowchart;
    if (mTimeline)
        delete mTimeline;
    if (mActorBindings)
        delete mActorBindings;
    if (mCameraSystem)
        delete mCameraSystem;
    if (mASLoader)
        delete mASLoader;
    if (mXlinkInfo)
        delete mXlinkInfo;
    if (mBgmInfo)
        delete mBgmInfo;
    if (mEventPackLoader)
        delete mEventPackLoader;
    if (mUsesHorseLayout)
        ui::unloadHorseLayout();
}

void EventResource::loadCommon(const sead::SafeString& event_name, const al::ByamlIter& event_info,
                               res::Handle* pack_handle, bool x) {
    res::LoadRequest request;
    request.mRequester = "EventResouceCommon";
    request.mPackHandle = pack_handle;
    request._22 = true;

    mXlinkInfo = new (mHeap) EventXlinkInfo;
    mXlinkInfo->init(x, event_info, mHeap, pack_handle);
    mXlinkInfo->initHiddenAssets(mHeap, event_info, event_name,
                                 mFlowchart ? mFlowchart->getEntryPoint() : event_name);

    if (ui::needsHorseLayout(event_name)) {
        mUsesHorseLayout = true;
        ui::loadHorseLayout(mHeap);
    }

    mFlags.change(Flag::IsDemo, event_name.findIndex("Demo") == 0);
    if (mFlags.isOff(Flag::IsDemo))
        return;

    mDemoName = event_name;
    {
        sead::FormatFixedSafeString<128> path("Demo/%s.bdemo", event_name.cstr());
        mDemoResHandle.requestLoad(path, &request);
    }

    mCameraSystem = new (mHeap) CameraSystem(mHeap);
    mCameraSystem->init(mDemoName.cstr(), event_info, pack_handle);

    bool exist_extra_model = false;
    if (event_info.tryGetBoolByKey(&exist_extra_model, "exist_extra_model") && exist_extra_model) {
        sead::FormatFixedSafeString<128> path("Model/%s.bfres", event_name.cstr());
        mFlags.change(Flag::HasExtraModel, mExtraModelResHandle.requestLoad(path, &request));
    }

    mASLoader = new (mHeap) res::DemoASLoader(event_name, mHeap);
    mASLoader->load(event_info, false, pack_handle);
}

void EventResource::initTimeline(const sead::SafeString& name) {
    mTimeline = new (mHeap) ResourceTimeline;
    mTimeline->setName(name);
    loadEventPack();
}

void EventResource::loadEventPack() {
    sead::FixedSafeString<64> path;
    if (mFlowchart)
        path.format("Event/%s.beventpack", mFlowchart->getName().cstr());
    else if (mTimeline)
        path.format("Event/%s.beventpack", mTimeline->getName().cstr());
    else
        return;

    if (res::ResourceMgrTask::instance()->getResourceSize(path, nullptr) == 0)
        return;

    res::TempResourceLoader::LoadArg load_arg;
    load_arg.retry_on_failure = true;
    load_arg.use_handle = true;
    load_arg.load_req.mRequester = "EventResource";
    load_arg.load_req._28 = false;
    load_arg.load_req.mPath = path;
    load_arg.load_req.mLoadDataAlignment = 0x100;
    load_arg.load_req._26 = false;

    res::TempResourceLoader::InitArg init_arg{};
    mEventPackLoader = new (mHeap) res::TempResourceLoader;
    res::ResourceMgrTask::instance()->initTempResourceLoader(mEventPackLoader, init_arg);
    mEventPackLoader->requestLoad(load_arg);
    mFlags.set(Flag::HasEventPack);
}

void EventResource::initFlowchart(const sead::SafeString& name,
                                  const sead::SafeString& entry_point) {
    mFlowchart = new (mHeap) ResourceFlowchart;
    mFlowchart->init(name, entry_point);
    loadEventPack();
}

void EventResource::loadEventResources(bool x) {
    if (mTimeline) {
        al::ByamlIter info;
        InfoData::instance()->getEntry(&info, mTimeline->getName(), mTimeline->getName());
        mTimeline->loadEventFlow(mHeap, info, mEventPackHandle);
        mBgmInfo = new (mHeap) EventBgmInfo;
        mBgmInfo->init(mTimeline->getName(), mHeap, true, info, mEventPackHandle);
        loadCommon(mTimeline->getName(), info, mEventPackHandle, x);
    }

    if (mFlowchart) {
        al::ByamlIter info;
        InfoData::instance()->getEntry(&info, mFlowchart->getName(), mFlowchart->getEntryPoint());
        mFlowchart->loadEventFlow(mHeap, mEventPackHandle);
        mBgmInfo = new (mHeap) EventBgmInfo;
        mBgmInfo->init(mFlowchart->getName(), mHeap, false, info, mEventPackHandle);
        loadCommon(mFlowchart->getName(), info, mEventPackHandle, x);
    }
}

bool EventResource::finishLoad(bool) {
    bool loaded = true;

    if (mFlags.isOff(Flag::FlowchartLoaded) && mFlowchart) {
        if (!mFlowchart->finishLoad()) {
            mLoadingFlags.set(LoadingFlag::Flowchart);
            loaded = false;
        } else if (mFlowchart->hasLoadFailed()) {
            mFlags.set(Flag::Failed);
            mFlags.set(Flag::FlowchartLoaded);
        } else if (!mActorBindings->isAllocated()) {
            mActorBindings->setType(ActorBindings::Type::Flowchart);
            if (!mFlowchart->setUpBindings(mActorBindings, mHeap))
                mFlags.set(Flag::Failed);
            mFlags.set(Flag::FlowchartLoaded);
        }
    }

    if (mFlags.isOff(Flag::TimelineLoaded) && mTimeline) {
        if (!mTimeline->finishLoad()) {
            mLoadingFlags.set(LoadingFlag::Timeline);
            loaded = false;
        } else if (mTimeline->hasLoadFailed()) {
            mFlags.set(Flag::Failed);
            mFlags.set(Flag::TimelineLoaded);
        } else if (!mActorBindings->isAllocated()) {
            mActorBindings->setType(ActorBindings::Type::Timeline);
            if (!mTimeline->setUpBindings(mActorBindings, mHeap))
                mFlags.set(Flag::Failed);
            mFlags.set(Flag::TimelineLoaded);
        }
    }

    if (mFlags.isOn(Flag::IsDemo) && mFlags.isOff(Flag::DemoInfoLoaded)) {
        if (mDemoResHandle.isReadyOrNeedsParse())
            mDemoResHandle.parseResource(nullptr);

        if (mDemoResHandle.isSuccess()) {
            auto* demo = sead::DynamicCast<res::Demo>(mDemoResHandle.getResource());
            mDemoInfo.init(demo, mDemoName);
            mFlags.set(Flag::DemoInfoLoaded);
        } else if (mDemoResHandle.checkLoadStatus()) {
            mFlags.set(Flag::DemoInfoLoaded);
        } else {
            mLoadingFlags.set(LoadingFlag::DemoData);
            loaded = false;
        }
    }

    bool ready = loaded;

    if (mFlags.isOff(Flag::CameraLoaded) && mCameraSystem) {
        if (mCameraSystem->finishLoad()) {
            mFlags.set(Flag::CameraLoaded);
        } else {
            mLoadingFlags.set(LoadingFlag::Camera);
            ready = false;
        }
        loaded &= mCameraSystem->getStatus() != CameraSystem::Status::Loading;
    }

    if (mFlags.isOn(Flag::HasExtraModel) && !mExtraModelParsed) {
        if (mFlags.isOff(Flag::ExtraModelLoaded) && mExtraModelResHandle.isReadyOrNeedsParse()) {
            LowPrioThreadMgr::Request request;
            request.flags = 4;
            request.delegate = &mParseExtraModelDelegate;
            request.lane_id = 2;
            if (!frm::submitLowPriorityRequest(request))
                mExtraModelParsed = true;
            mFlags.set(Flag::ExtraModelLoaded);
        }
        mLoadingFlags.set(LoadingFlag::ExtraModel);
        ready = false;
        loaded &= mFlags.isOn(Flag::ExtraModelLoaded);
    }

    if (mASLoader && mFlags.isOff(Flag::ASLoaded)) {
        if (mASLoader->finishLoad()) {
            if (mASLoader->hasFailed())
                mFlags.set(Flag::Failed);
            mFlags.set(Flag::ASLoaded);
        } else {
            mLoadingFlags.set(LoadingFlag::ExtraAS);
            loaded = false;
            ready = false;
        }
    }

    if (mFlags.isOff(Flag::BgmLoaded) && mBgmInfo) {
        if (mBgmInfo->finishLoad(mDemoName)) {
            mFlags.set(Flag::BgmLoaded);
        } else {
            mLoadingFlags.set(LoadingFlag::Sound);
            loaded = false;
            ready = false;
        }
    }

    if (mFlags.isOff(Flag::HorseLayoutLoaded) && mUsesHorseLayout) {
        if (ui::loadHorseLayoutRes()) {
            if (ui::hasHorseLayoutLoadFailed()) {
                mFlags.set(Flag::Failed);
                mFlags.set(Flag::HorseLayoutLoaded);
            } else {
                mFlags.set(Flag::HorseLayoutLoaded);
            }
        } else {
            mLoadingFlags.set(LoadingFlag::Layout);
            loaded = false;
            ready = false;
        }
    }

    if (loaded && !(mXlinkInfo && mXlinkInfo->isLoading())) {
        mFlags.set(Flag::EventPackUnloaded);
        unloadEventPack();
    }
    ready &= mEventPackLoader == nullptr;

    if (mFlags.isOff(Flag::XlinkLoaded) && mXlinkInfo) {
        if (mXlinkInfo->finishLoad(mFlags.isOn(Flag::_40000))) {
            mFlags.set(Flag::XlinkLoaded);
        } else {
            mLoadingFlags.set(LoadingFlag::XLink);
            ready = false;
        }
    }

    return ready;
}

bool EventResource::areCameraAndModelAndXlinkReady() {
    if (mCameraSystem && !mCameraSystem->finishLoad())
        return false;

    if (mFlags.isOn(Flag::ExtraModelLoaded) && !mExtraModelParsed)
        return false;

    if (mFlags.isOff(Flag::XlinkLoaded) && mXlinkInfo) {
        if (!mXlinkInfo->finishLoad(true))
            return false;
        mFlags.set(Flag::XlinkLoaded);
    }
    return true;
}

inline void EventResource::unloadEventPack() {
    if (!mEventPackLoader)
        return;
    delete mEventPackLoader;
    mEventPackLoader = nullptr;
}

bool EventResource::processResourceLoad(bool x) {
    mLoadingFlags.makeAllZero();
    mFlags.change(Flag::_20000, x);

    if (mFlags.isOn(Flag::Cancelled) || mFlags.isOn(Flag::Failed)) {
        unloadEventPack();
        return true;
    }

    if (mFlags.isOff(Flag::LoadRequested)) {
        bool pack_ready = true;
        if (mFlags.isOn(Flag::HasEventPack)) {
            if (mEventPackLoader->getResourceForLoadRequest(nullptr)) {
                mEventPackHandle = mEventPackLoader->getHandle();
            } else if (mEventPackLoader->isLoading() && mFlags.isOff(Flag::Cancelled)) {
                pack_ready = false;
            } else {
                if (mEventPackLoader)
                    delete mEventPackLoader;
                mEventPackLoader = nullptr;
                mFlags.set(Flag::Failed);
            }
        }

        if (pack_ready) {
            if (mFlags.isOn(Flag::Failed))
                return true;
            loadEventResources(x);
            mFlags.set(Flag::LoadRequested);
        }
        mLoadingFlags.set(LoadingFlag::EventPack);
    }

    if (mFlags.isOn(Flag::LoadRequested) && finishLoad(false))
        return true;
    return false;
}

bool EventResource::load(bool wait) {
    const auto interval = sead::TickSpan::makeFromMilliSeconds(1);
    for (s32 i = 0; mEventPackLoader; ++i) {
        if (processResourceLoad(mFlags.isOn(Flag::_20000)))
            return true;
        if (!wait && mEventPackLoader)
            return false;
        sead::Thread::sleep(interval);
        if (i % 1000 == 0) {
            sead::FixedSafeString<128> status;
            formatInitStatus(&status);
        }
    }
    return true;
}

void EventResource::cancelLoad() {
    mFlags.set(Flag::Cancelled);
}

void* eventFlowAlloc(size_t size, size_t alignment, void* userdata) {
    auto* heap = static_cast<sead::Heap*>(userdata);
    if (!heap)
        return nullptr;
    return heap->tryAlloc(size, static_cast<int>(alignment));
}

void eventFlowFree(void* ptr, void* userdata) {
    auto* heap = static_cast<sead::Heap*>(userdata);
    if (heap)
        heap->free(ptr);
}

void EventResource::addExtraModelRes(res::Handle* handle) {
    if (handle->requestedLoad())
        return;
    if (!mModelRes || mFlags.isOff(Flag::HasExtraModel) || !mExtraModelResHandle.getUnit())
        return;

    res::SimplePackedLoadRequest request;
    request.mRequester = "EventAddExtraModelRes";
    request.mPack = &mExtraModelResHandle;
    handle->load(sead::SafeString::cEmptyString, &request);
}

}  // namespace ksys::evt
