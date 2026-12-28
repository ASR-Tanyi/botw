#pragma once

#include <heap/seadHeap.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actBoneHandle.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace uking::act {

/// Moves a bone to make a piece of cloth react to something.
class ClothReactionSubUnit {
public:
    ClothReactionSubUnit() = default;

    virtual void activate();
    virtual void deactivate();
    virtual ~ClothReactionSubUnit();
    virtual void resetBone();
    virtual void calc() {}
    virtual bool isBodyInactive() { return false; }

    bool isActive() const { return mIsActive; }
    void unbindBoneHandle();

protected:
    /* 0x08 */ ksys::act::Actor* mActor = nullptr;
    /* 0x10 */ sead::SafeString mClothName;
    /* 0x20 */ sead::SafeString mBoneName;
    /* 0x30 */ bool mIsActive = true;
    /* 0x38 */ ksys::act::BoneHandle mBoneHandle;
};
KSYS_CHECK_SIZE_NX150(ClothReactionSubUnit, 0xe0);

/// Reacts to attacks.
class ClothReactionDamage;
/// Reacts to the ground.
class ClothReactionBgGround;
/// Reacts to walls.
class ClothReactionWall;
/// Follows the player.
class ClothReactionPlayerMtx;

/// Makes the cloth of an actor (such as a weapon) move.
// TODO: incomplete
class ClothReactionUnit {
public:
    virtual ~ClothReactionUnit();

    void unbindBoneHandles();
    void preCalcMaybe();
    void calcGroundUnits();

    void activate() {
        if (mDamage)
            mDamage->activate();
        if (mBgGround)
            mBgGround->activate();
        if (mWall)
            mWall->activate();
        if (mPlayerMtx)
            mPlayerMtx->activate();
    }

    void resetBones() {
        if (mDamage)
            mDamage->resetBone();
        if (mBgGround)
            mBgGround->resetBone();
        if (mWall)
            mWall->resetBone();
        if (mPlayerMtx)
            mPlayerMtx->resetBone();
    }

private:
    // 0x00000071006f8274
    void updateDamageReaction();

    /* 0x08 */ ksys::act::Actor* mActor = nullptr;
    /* 0x10 */ ClothReactionSubUnit* mDamage = nullptr;
    /* 0x18 */ ClothReactionSubUnit* mBgGround = nullptr;
    /* 0x20 */ ClothReactionSubUnit* mWall = nullptr;
    /* 0x28 */ ClothReactionSubUnit* mPlayerMtx = nullptr;
};
KSYS_CHECK_SIZE_NX150(ClothReactionUnit, 0x30);

}  // namespace uking::act
