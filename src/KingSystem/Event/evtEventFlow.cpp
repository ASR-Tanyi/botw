#include "KingSystem/Event/evtEventFlow.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actBaseProcHeapMgr.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/Event/evtActorBinding.h"
#include "KingSystem/Event/evtActorBindings.h"
#include "KingSystem/Event/evtEventResource.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Event/evtSysActors.h"

namespace ksys {
// TODO: move this to a header.
s32 getSceneStatus();
}  // namespace ksys

namespace ksys::evt {

// The name of this tag is unknown.
static constexpr u32 cTagNoPreload = 0x6cd89c18;

EventFlow* EventFlow::sCurrentEventFlow;

EventFlow::EventFlow() {
    setState(State::_0);
    mUnloadTimer = -1;
    _140 = sead::Vector2f::zero;
    _138 = _140;
    mResource = nullptr;
    mHeap = nullptr;
    _120 = false;
    mRefCount = 0;
}

void EventFlow::init(sead::Heap* heap, const sead::SafeString& event_name,
                     const sead::SafeString& entry_point, const al::ByamlIter& iter) {
    sCurrentEventFlow = this;
    mEventName = event_name;
    mEntryPointName = entry_point;
    mIter = iter;
    mResource = new (heap) EventResource(heap);
    mHeap = heap;
    mResource->setFlag800();
    _120 = false;
    mRefCount = 0;
    setState(State::_1);
    sCurrentEventFlow = nullptr;
}

// NON_MATCHING: the order of two stores (mState and mUnloadTimer)
void EventFlow::calc(bool x) {
    sCurrentEventFlow = this;

    if (mState == State::_1) {
        if (mStateFrame == 0) {
            bool is_timeline = false;
            mIter.tryGetBoolByKey(&is_timeline, "is_timeline");
            if (is_timeline)
                mResource->initTimeline(mEventName);
            else
                mResource->initFlowchart(mEventName, mEntryPointName);
        }

        if (mResource->processResourceLoad(x)) {
            if (mResource->hasFailedToLoad()) {
                if (mResource)
                    delete mResource;
                mResource = nullptr;
                setState(State::_0);
                mUnloadTimer = -1;
                return;
            }
            setState(State::_2);
        }
    }

    if (mState == State::_2) {
        if (mStateFrame == 0)
            allocActorInfos();
        if (createActors(x))
            setState(State::_3);
    }

    if (mUnloadTimer >= 0) {
        switch (mState) {
        case State::_0:
            mUnloadTimer = -1;
            break;
        case State::_2:
            for (s32 i = 0; i < mActorInfos.size(); ++i)
                mActorInfos[i].handle.deleteProc();
            [[fallthrough]];
        case State::_3:
            mUnloadTimer = -1;
            setState(State::_5);
            break;
        default:
            ++mUnloadTimer;
            break;
        }
    }

    if (mState == State::_5) {
        if (mStateFrame == 0) {
            for (s32 i = 0; i < mActorInfos.size(); ++i) {
                auto* actor = sead::DynamicCast<act::Actor>(mActorInfos[i].link.getProc(nullptr));
                if (actor)
                    actor->deleteLater(act::BaseProc::DeleteReason::_0);
            }
        }

        bool actors_deleted = true;
        for (s32 i = 0; i < mActorInfos.size(); ++i) {
            if (mActorInfos[i].link.hasProc())
                actors_deleted = false;
            else
                mActorInfos[i].link.reset();
        }

        if (mResource->areCameraAndModelAndXlinkReady() && actors_deleted) {
            mActorInfos.freeBuffer();
            if (mResource)
                delete mResource;
            mResource = nullptr;
            setState(State::_0);
            mUnloadTimer = -1;
        }
    }

    ++mStateFrame;
    sCurrentEventFlow = nullptr;
}

static bool isEventTag(const sead::SafeString& name) {
    return name == "EventTag";
}

void EventFlow::allocActorInfos() {
    const auto* bindings = mResource->getActorBindings();

    s32 num_actors = 0;
    for (s32 i = 0; i < bindings->getNumBindings(); ++i) {
        const auto* binding = bindings->getBinding(i);
        if (binding->getActorCreateMode(nullptr) != ActorBinding::ActorCreateMode::k0)
            continue;

        const sead::SafeString name = binding->getActorName();
        if (isEventTag(name))
            continue;
        if (Manager::instance()->getSysActors()->sub_7100DC7F58(name))
            continue;

        if (!act::InfoData::instance()->hasTag(name.cstr(), cTagNoPreload))
            ++num_actors;
    }

    if (num_actors == 0)
        return;

    mActorInfos.tryAllocBuffer(num_actors, mHeap);

    s32 idx = 0;
    for (s32 i = 0; i < bindings->getNumBindings(); ++i) {
        const auto* binding = bindings->getBinding(i);
        if (binding->getActorCreateMode(nullptr) != ActorBinding::ActorCreateMode::k0)
            continue;

        const sead::SafeString name = binding->getActorName();
        if (isEventTag(name))
            continue;
        if (Manager::instance()->getSysActors()->sub_7100DC7F58(name))
            continue;

        if (!act::InfoData::instance()->hasTag(name.cstr(), cTagNoPreload)) {
            auto& info = mActorInfos[idx++];
            info.binding = binding;
            info.requested = false;
        }
    }
}

// NON_MATCHING: stack
bool EventFlow::createActors(bool x) {
    bool ready = true;
    for (s32 i = 0; i < mActorInfos.size(); ++i) {
        auto& info = mActorInfos[i];
        if (info.requested) {
            if (info.link.hasProc())
                continue;

            if (info.handle.isProcReady()) {
                auto* actor = sead::DynamicCast<act::Actor>(info.handle.releaseProc());
                actor->getActorFlags2().set(act::Actor::ActorFlag2::NoDistanceCheck);
                info.link.acquire(actor, false);
            } else if (info.handle.isAllocatedOrFailed()) {
                ready = false;
            }
        } else {
            act::InstParamPack params;
            if (x)
                params->add(true, "@SB");
            auto* heap = x ? mHeap : act::BaseProcHeapMgr::instance()->getHeap();
            info.requested = act::ActorCreator::instance()->requestCreateActor(
                info.binding->getActorName().cstr(), heap, &info.handle, &params, nullptr, 1);
            ready = false;
        }
    }
    return ready;
}

void EventFlow::setState4() {
    setState(State::_4);
}

void EventFlow::setState3() {
    setState(State::_3);
}

bool EventFlow::isUnloaded() const {
    if (mState == State::_0)
        return true;

    if (mResource) {
        sead::FixedSafeString<128> status;
        mResource->formatInitStatus(&status);
    }
    return false;
}

act::Actor* EventFlow::getActor(const ActorBinding* binding) const {
    for (s32 i = 0; i < mActorInfos.size(); ++i) {
        const auto& info = mActorInfos[i];
        if (info.binding == binding)
            return sead::DynamicCast<act::Actor>(info.link.getProc(nullptr));
    }
    return nullptr;
}

void EventFlow::unload(bool x) {
    if (x) {
        if ((!_120 || mRefCount != 1) && (mRefCount > 0 || getSceneStatus() == 4 ||
                                          Manager::instance()->getFlags1d2f4().isOn(0x80000))) {
            // Nothing to report.
        } else {
            sead::FormatFixedSafeString<128> name("%s<%s>", mEventName.cstr(),
                                                  mEntryPointName.cstr());
            return;
        }
    } else {
        mRefCount = 1;
    }

    --mRefCount;
    if (mRefCount == 0) {
        mUnloadTimer = 0;
        if (mResource)
            mResource->setFlag40000();
    }
}

void EventFlow::clear() {
    if (mState == State::_0)
        return;

    for (s32 i = 0; i < mActorInfos.size(); ++i) {
        if (mActorInfos[i].link.hasProc())
            mActorInfos[i].link.reset();
    }
    mActorInfos.freeBuffer();

    if (mResource)
        delete mResource;
    mResource = nullptr;
    setState(State::_0);
    mUnloadTimer = -1;
    mRefCount = 0;
}

bool EventFlow::loadEventResource(bool x) {
    return mResource ? mResource->load(x) : true;
}

}  // namespace ksys::evt
