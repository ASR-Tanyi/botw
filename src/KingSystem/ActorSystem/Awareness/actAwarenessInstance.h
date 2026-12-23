#pragma once

#include <basis/seadTypes.h>
#include <prim/seadTypedBitFlag.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

// FIXME
class AwarenessInstance {
public:
    enum class Flag : u8 {
        _8 = 8,
        _10 = 0x10,
        _80 = 0x80,
    };

    AwarenessInstance();
    virtual ~AwarenessInstance();

    void calcForEvent();
    void calc();
    void calc2();

    bool checkFlag(Flag flag) const { return mFlags.isOn(flag); }
    void setFlag(Flag flag) { mFlags.set(flag); }
    void resetFlag(Flag flag) { mFlags.reset(flag); }

    u8 _8[0x334 - 0x8];
    sead::TypedBitFlag<Flag> mFlags;
    u32 _338;
};
KSYS_CHECK_SIZE_NX150(AwarenessInstance, 0x340);

}  // namespace ksys::act
