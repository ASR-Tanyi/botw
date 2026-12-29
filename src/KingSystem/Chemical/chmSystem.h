#pragma once

#include <container/seadPtrArray.h>
#include <heap/seadDisposer.h>
#include <prim/seadBitFlag.h>
#include <thread/seadCriticalSection.h>
#include <thread/seadThread.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::chm {

class World;

class System {
    SEAD_SINGLETON_DISPOSER(System)
    System();
    virtual ~System();

public:
    // 0x0000007100d9938c
    void init(sead::Heap* heap);
    // 0x0000007100d9979c
    u32 issueId();

    // The purpose of this is unclear: it looks like the remains of a debug log.
    static void notifyDebugMaybe(const void* source) {
        if (instance()->_84.isOff(1))
            return;
        sead::ThreadMgr::instance()->getCurrentThread();
        if (instance() != source)
            instance()->_85 = 100;
    }

private:
    /* 0x28 */ sead::CriticalSection _28;
    /* 0x68 */ sead::PtrArray<World> mWorlds;
    /* 0x78 */ sead::Heap* mHeap;
    /* 0x80 */ u32 mNextId;
    /* 0x84 */ sead::BitFlag8 _84;
    /* 0x85 */ u8 _85;
    /* 0x88 */ sead::CriticalSection _88;
};
KSYS_CHECK_SIZE_NX150(System, 0xc8);

}  // namespace ksys::chm
