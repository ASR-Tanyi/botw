#pragma once

#include <container/seadPtrArray.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadBitFlag.h>
#include <thread/seadAtomic.h>
#include <thread/seadCriticalSection.h>
#include <thread/seadThread.h>
#include "KingSystem/Utils/Types.h"

namespace agl {
class DrawContext;
}

namespace ksys::chm {

class World;

class System : public sead::hostio::Node {
    SEAD_SINGLETON_DISPOSER(System)
    System() = default;
    virtual ~System();

public:
    void init(sead::Heap* heap);

    void preCalc();
    void calcObjects();
    void calcElements();
    /// Updates some of the objects. This allows the work to be split between several threads.
    /// @param start  Start of the range of objects (between 0 and 1)
    /// @param end  End of the range (between 0 and 1)
    void updateObjects(f32 start, f32 end);
    void draw(agl::DrawContext* context);

    void addWorld(World* world);
    void removeWorld(World* world);
    u32 issueId();

    sead::Heap* getHeap() const { return mHeap; }
    sead::CriticalSection* getElementCS() { return &_28; }
    // TODO: rename
    bool isFlag4On() const { return _84.isOn(4); }

    // The purpose of this is unclear: it looks like the remains of a debug log.
    // The line number is not used, but some calls that only differ by it were not merged.
    static void notifyDebugMaybe(const void* source, [[maybe_unused]] s32 line = 0) {
        if (instance()->_84.isOff(1))
            return;
        sead::ThreadMgr::instance()->getCurrentThread();
        if (instance() != source)
            instance()->_85 = 100;
    }

private:
    /* 0x28 */ sead::CriticalSection _28;
    /* 0x68 */ sead::PtrArray<World> mWorlds;
    /* 0x78 */ sead::Heap* mHeap = nullptr;
    /* 0x80 */ sead::Atomic<u32> mNextId = 1;
    /* 0x84 */ sead::BitFlag8 _84;
    /* 0x85 */ u8 _85 = 0;
    /* 0x88 */ sead::CriticalSection _88;
};
KSYS_CHECK_SIZE_NX150(System, 0xc8);

}  // namespace ksys::chm
