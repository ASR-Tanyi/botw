#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class Actor;

// TODO: incomplete
class BoneControlEyeball {
public:
    explicit BoneControlEyeball(Actor* actor);

    /// Resets all angles.
    // 0x0000007100d839a8
    void reset();

    void setLookAtPos(const sead::Vector3f& pos) {
        mLookAtPos.x = pos.x;
        mLookAtPos.y = pos.y;
        mLookAtPos.z = pos.z;
    }

private:
    friend class BoneControl;

    /* 0x00 */ Actor* mActor;
    /* 0x08 */ sead::Vector3f mLookAtPos = sead::Vector3f::zero;
    /* 0x14 */ u8 _14[0x24 - 0x14];
    /* 0x24 */ u32 mStateFlags = 0;
    /* 0x28 */ f32 mRotSpeedMaybe = 1.0;
    /* 0x30 */ u8 _30[0x48 - 0x30];
};
KSYS_CHECK_SIZE_NX150(BoneControlEyeball, 0x48);

}  // namespace ksys::act
