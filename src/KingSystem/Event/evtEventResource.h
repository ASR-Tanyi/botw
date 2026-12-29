#pragma once

#include <basis/seadTypes.h>
#include <evfl/EvflAllocator.h>
#include <prim/seadBitFlag.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::evt {

// TODO: incomplete
class EventResource {
public:
    explicit EventResource(sead::Heap* heap);
    virtual ~EventResource();

    // 0x0000007100dc34f8
    bool load(bool x);
    // 0x0000007100dc3698
    void sub_7100DC3698();
    // 0x0000007100dc3368
    bool areCameraAndModelAndXlinkReady() const;
    // 0x0000007100dc33d4
    bool processResourceLoad(bool x);

    void* getFlowchart() const { return mFlowchart; }
    bool isFlagSet(u32 flag) const { return mFlags.isOn(flag); }

private:
    u8 _8[0x18 - 8];
    void* mFlowchart;
    u8 _20[0x1b8 - 0x20];
    void* mXlinkInfo;
    u8 _1c0[0x1e0 - 0x1c0];
    sead::BitFlag32 mFlags;
    u8 _1e4[0x208 - 0x1e4];
};
KSYS_CHECK_SIZE_NX150(EventResource, 0x208);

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
