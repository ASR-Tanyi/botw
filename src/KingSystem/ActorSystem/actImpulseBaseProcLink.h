#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace ksys::phys {
class RigidBody;
}

namespace ksys::act {

/// Information about the actor that has collided with an actor. See Actor::mImpulseBaseProcLink.
// TODO: incomplete
class ImpulseBaseProcLink : public BaseProcLink {
public:
    /* 0x10 */ phys::RigidBody* mBody;
    /* 0x18 */ f32 mImpulse;
    /* 0x1c */ f32 _1c;
    /* 0x20 */ sead::Vector3f mDirection;
    /* 0x2c */ sead::Matrix34f mMtx;
    /* 0x5c */ sead::Vector3f mPos;
    /* 0x68 */ s32 mDamage;
    /* 0x6c */ sead::BitFlag8 mFlags;
    /* 0x6d */ s8 mDamageLevel;
};

}  // namespace ksys::act
