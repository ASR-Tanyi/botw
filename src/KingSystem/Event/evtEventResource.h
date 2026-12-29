#pragma once

#include <basis/seadTypes.h>
#include <evfl/EvflAllocator.h>
#include <prim/seadBitFlag.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Event/evtDemoInfo.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::act {
class Actor;
}

namespace ksys::res {
class Handle;
}

namespace ksys::evt {

class ActorBindings;
class EventXlinkInfo;
class ResourceFlowchart;
class ResourceTimeline;

// TODO: incomplete
class EventResource {
public:
    explicit EventResource(sead::Heap* heap);
    virtual ~EventResource();

    // 0x0000007100dc28dc
    void initTimeline(const sead::SafeString& name);
    // 0x0000007100dc2b7c
    void initFlowchart(const sead::SafeString& name, const sead::SafeString& entry_point);
    // 0x00000071008b5ac4
    void formatInitStatus(sead::BufferedSafeString* status) const;
    // 0x0000007100dc34f8
    bool load(bool x);
    // 0x0000007100dc421c
    void addExtraModelRes(res::Handle* handle);
    // 0x0000007100dc3698
    void sub_7100DC3698();
    // 0x0000007100dc3368
    bool areCameraAndModelAndXlinkReady() const;
    // 0x0000007100dc33d4
    bool processResourceLoad(bool x);

    ResourceFlowchart* getFlowchart() const { return mFlowchart; }
    ResourceTimeline* getTimeline() const { return mTimeline; }
    ActorBindings* getActorBindings() const { return mActorBindings; }
    void* get1a8() const { return _1a8; }
    EventXlinkInfo* getXlinkInfo() const { return mXlinkInfo; }
    void* getModelRes() const { return mModelRes; }
    const DemoInfo& getDemoInfo() const { return mDemoInfo; }
    void setFlag800() { mFlags.set(0x800); }
    void setFlag40000() { mFlags.set(0x40000); }
    /// Whether the resources have been loaded in advance by an EventFlow.
    bool isFlag800Set() const { return mFlags.isOn(0x800); }
    bool hasFailedToLoad() const { return mFlags.isOn(0x1000); }
    bool isFlagSet(u32 flag) const { return mFlags.isOn(flag); }

private:
    ResourceFlowchart* mFlowchart;
    ResourceTimeline* mTimeline;
    ActorBindings* mActorBindings;
    DemoInfo mDemoInfo;
    u8 _c0[0x1a8 - 0xc0];
    void* _1a8;
    void* mModelRes;
    EventXlinkInfo* mXlinkInfo;
    u8 _1c0[0x1e0 - 0x1c0];
    sead::BitFlag32 mFlags;
    u8 _1e4[0x208 - 0x1e4];
};
KSYS_CHECK_SIZE_NX150(EventResource, 0x208);

// 0x0000007100dc36f4
bool sub_7100DC36F4(act::Actor* actor, void* a2, void* model_res, bool a4);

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
