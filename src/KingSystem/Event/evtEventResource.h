#pragma once

#include <basis/seadTypes.h>
#include <evfl/EvflAllocator.h>
#include <prim/seadBitFlag.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Event/evtDemoInfo.h"
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Resource/resModelResourceHandle.h"
#include "KingSystem/Utils/Thread/Task.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::act {
class Actor;
}

namespace al {
class ByamlIter;
}

namespace ksys::res {
class DemoASLoader;
class ModelResource;
class TempResourceLoader;
}  // namespace ksys::res

namespace ksys::evt {

class ActorBindings;
class CameraSystem;
class EventBgmInfo;
class EventXlinkInfo;
class ResourceFlowchart;
class ResourceTimeline;

/// Loads everything that is needed for an event.
class EventResource {
public:
    explicit EventResource(sead::Heap* heap);
    virtual ~EventResource();

    void initTimeline(const sead::SafeString& name);
    void initFlowchart(const sead::SafeString& name, const sead::SafeString& entry_point);

    /// @param wait  Whether to block until everything has been loaded
    /// @return whether the load has finished.
    bool load(bool wait);
    /// @return true if the load completed (succeeded or failed), false if it is still ongoing.
    bool processResourceLoad(bool x);
    void cancelLoad();
    bool areCameraAndModelAndXlinkReady();
    /// Writes the names of the resources that are still being loaded.
    void formatInitStatus(sead::BufferedSafeString* status) const;

    void addExtraModelRes(res::Handle* handle);

    ResourceFlowchart* getFlowchart() const { return mFlowchart; }
    ResourceTimeline* getTimeline() const { return mTimeline; }
    ActorBindings* getActorBindings() const { return mActorBindings; }
    res::DemoASLoader* getASLoader() const { return mASLoader; }
    EventXlinkInfo* getXlinkInfo() const { return mXlinkInfo; }
    res::ModelResource* getModelRes() const { return mModelRes; }
    const DemoInfo& getDemoInfo() const { return mDemoInfo; }
    void setFlag800() { mFlags.set(Flag::_800); }
    void setFlag40000() { mFlags.set(Flag::_40000); }
    /// Whether the resources have been loaded in advance by an EventFlow.
    bool isFlag800Set() const { return mFlags.isOn(Flag::_800); }
    bool hasFailedToLoad() const { return mFlags.isOn(Flag::Failed); }

private:
    enum class Flag : u32 {
        IsDemo = 0x1,
        FlowchartLoaded = 0x2,
        TimelineLoaded = 0x4,
        DemoInfoLoaded = 0x8,
        CameraLoaded = 0x10,
        ExtraModelLoaded = 0x20,
        HasExtraModel = 0x40,
        ASLoaded = 0x80,
        XlinkLoaded = 0x100,
        BgmLoaded = 0x200,
        HorseLayoutLoaded = 0x400,
        _800 = 0x800,
        Failed = 0x1000,
        LoadRequested = 0x2000,
        HasEventPack = 0x4000,
        EventPackUnloaded = 0x8000,
        Cancelled = 0x10000,
        _20000 = 0x20000,
        _40000 = 0x40000,
    };

    /// Resources that are still being loaded.
    enum class LoadingFlag : u16 {
        Flowchart = 0x1,
        Timeline = 0x2,
        DemoData = 0x4,
        Camera = 0x8,
        ExtraModel = 0x10,
        ExtraAS = 0x20,
        XLink = 0x40,
        Sound = 0x80,
        Layout = 0x100,
        EventPack = 0x200,
    };

    bool parseExtraModelRes(void*);
    void loadEventPack();
    void unloadEventPack();
    void loadEventResources(bool x);
    void loadCommon(const sead::SafeString& event_name, const al::ByamlIter& event_info,
                    res::Handle* pack_handle, bool x);
    bool finishLoad(bool x);

    ResourceFlowchart* mFlowchart;
    ResourceTimeline* mTimeline;
    ActorBindings* mActorBindings;
    DemoInfo mDemoInfo;
    res::Handle mDemoResHandle;
    sead::FixedSafeString<32> mDemoName;
    CameraSystem* mCameraSystem;
    sead::Heap* mHeap;
    res::ModelResourceHandle mExtraModelResHandle;
    res::DemoASLoader* mASLoader;
    res::ModelResource* mModelRes;
    EventXlinkInfo* mXlinkInfo;
    EventBgmInfo* mBgmInfo;
    res::TempResourceLoader* mEventPackLoader;
    sead::TypedBitFlag<LoadingFlag> mLoadingFlags;
    bool mUsesHorseLayout;
    bool mExtraModelParsed;
    res::Handle* mEventPackHandle;
    sead::TypedBitFlag<Flag> mFlags;
    TaskDelegateT<EventResource> mParseExtraModelDelegate{this, &EventResource::parseExtraModelRes};
};
KSYS_CHECK_SIZE_NX150(EventResource, 0x208);

// NON_MATCHING: some of the strings are appended differently (the length is calculated by a call)
inline void EventResource::formatInitStatus(sead::BufferedSafeString* status) const {
    status->clear();
    if (mLoadingFlags.isOn(LoadingFlag::EventPack))
        status->append("EventPack,");
    if (mLoadingFlags.isOn(LoadingFlag::Flowchart))
        status->append("Flowchart,");
    if (mLoadingFlags.isOn(LoadingFlag::Timeline))
        status->append("Timeline,");
    if (mLoadingFlags.isOn(LoadingFlag::DemoData))
        status->append("DemoData,");
    if (mLoadingFlags.isOn(LoadingFlag::Camera))
        status->append("Camera,");
    if (mLoadingFlags.isOn(LoadingFlag::ExtraModel))
        status->append("ExtraModel,");
    if (mLoadingFlags.isOn(LoadingFlag::ExtraAS))
        status->append("ExtraAS,");
    if (mLoadingFlags.isOn(LoadingFlag::XLink))
        status->append("XLink,");
    if (mLoadingFlags.isOn(LoadingFlag::Sound))
        status->append("Sound,");
    if (mLoadingFlags.isOn(LoadingFlag::Layout))
        status->append("Layout,");
}

// 0x0000007100dc36f4
bool sub_7100DC36F4(act::Actor* actor, res::DemoASLoader* as_loader, res::ModelResource* model_res,
                    bool a4);

void* eventFlowAlloc(size_t size, size_t alignment, void* userdata);
void eventFlowFree(void* ptr, void* userdata);

inline evfl::AllocateArg makeEvflAllocateArg(sead::Heap* heap) {
    evfl::AllocateArg arg{};
    arg.alloc = eventFlowAlloc;
    arg.free = eventFlowFree;
    arg.alloc_userdata = heap;
    arg.free_userdata = heap;
    return arg;
}

}  // namespace ksys::evt
