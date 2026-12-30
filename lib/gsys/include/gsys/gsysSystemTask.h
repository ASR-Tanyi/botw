#pragma once

#include <basis/seadTypes.h>
#include <prim/seadBitFlag.h>

namespace gsys {

// TODO: incomplete
class SystemTask {
public:
    static SystemTask* instance() { return sInstance; }

    bool isPaused() const { return mFlags.isOnBit(0); }

private:
    static SystemTask* sInstance;

    u8 _0[0x578];
    sead::BitFlag32 mFlags;
};

}  // namespace gsys
