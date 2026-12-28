#pragma once

#include <basis/seadNew.h>
#include <heap/seadHeap.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "Game/Actor/actBoneMtxHandle.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBoneHandle.h"
#include "KingSystem/Physics/Cloth/physClothSet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Moves a bone to make a piece of cloth react to something.
class ClothReactionSubUnit {
public:
    struct Arg {
        sead::SafeString cloth_name;
        sead::SafeString bone_name;
    };

    virtual void activate() {
        activateCloth();
        mIsActive = true;
    }
    virtual void deactivate() {
        deactivateCloth();
        mIsActive = false;
    }
    virtual ~ClothReactionSubUnit() = default;
    virtual void resetBone() = 0;
    virtual void calc() = 0;
    virtual bool isBodyInactive() { return false; }

    bool isActive() const { return mIsActive; }

    bool init(ksys::act::Actor* actor, const Arg& arg) {
        mActor = actor;
        mClothName = arg.cloth_name;
        mBoneName = arg.bone_name;
        return mActor && !mBoneName.isEmpty() && !mClothName.isEmpty();
    }

protected:
    void activateCloth() { activateCloth(mActor->getPhysics(), mClothName); }
    void deactivateCloth() { deactivateCloth(mActor->getPhysics(), mClothName); }

    static void activateCloth(ksys::phys::InstanceSet* physics, const sead::SafeString& name) {
        if (physics && physics->getClothSet())
            physics->getClothSet()->sub_710121952C(name);
    }

    static void deactivateCloth(ksys::phys::InstanceSet* physics, const sead::SafeString& name) {
        if (physics && physics->getClothSet())
            physics->getClothSet()->sub_71012197E0(name);
    }

    /* 0x08 */ ksys::act::Actor* mActor = nullptr;
    /* 0x10 */ sead::SafeString mClothName;
    /* 0x20 */ sead::SafeString mBoneName;
    /* 0x30 */ bool mIsActive = true;
};
KSYS_CHECK_SIZE_NX150(ClothReactionSubUnit, 0x38);

class ClothReactionBoneUnit : public ClothReactionSubUnit {
public:
    ~ClothReactionBoneUnit() override { unbind(); }
    void resetBone() override;
    void calc() override;

    void unbindBoneHandle();

protected:
    void unbind() {
        if (mActor)
            mActor->removeBoneHandle(&mBoneHandle);
    }

    void bind() {
        if (!mBoneName.isEmpty()) {
            mActor->removeBoneHandle(&mBoneHandle);
            mBoneHandle.setName(mBoneName);
            mActor->addBoneHandle(&mBoneHandle, false);
        }
    }

    /* 0x38 */ ksys::act::BoneHandle mBoneHandle;
};
KSYS_CHECK_SIZE_NX150(ClothReactionBoneUnit, 0xe0);

/// Moves the bone to a surface.
class ClothReactionSurfaceUnit : public ClothReactionBoneUnit {
protected:
    ClothReactionSurfaceUnit() : ClothReactionBoneUnit() {}

    void updateBone(f32 offset, const sead::Vector3f& pos, const sead::Vector3f& normal);

    void setLocalPosFromWorldPos(const sead::Vector3f& pos) {
        sead::Matrix34f inverse;
        inverse.setInverse(mActor->getMtx());
        mLocalPos.setMul(inverse, pos);
    }

    /* 0xe0 */ sead::Vector3f mLocalPos{0, -1, 0};
    /* 0xec */ f32 mMoveSpeed = 10.0f;
    /* 0xf0 */ bool mIsTouching = false;
    /* 0xf4 */ f32 mOffset = 0.0f;
};
KSYS_CHECK_SIZE_NX150(ClothReactionSurfaceUnit, 0xf8);

/// Reacts to the ground.
class ClothReactionBgGround : public ClothReactionSurfaceUnit {
public:
    struct Arg : ClothReactionSubUnit::Arg {
        f32 move_speed = 10.0f;
        f32 offset = 0.0f;
        bool use_reset_pos = false;
        sead::Vector3f reset_pos{0, 0, 0};
    };

    ClothReactionBgGround() {}

    bool init(ksys::act::Actor* actor, const Arg& arg) {
        if (!ClothReactionSubUnit::init(actor, arg))
            return false;
        mMoveSpeed = arg.move_speed;
        mOffset = arg.offset;
        mUseResetPos = arg.use_reset_pos;
        mResetPos = arg.reset_pos;
        return true;
    }

    void deactivate() override {
        mIsTouching = false;
        ClothReactionSubUnit::deactivate();
    }
    void resetBone() override;
    void calc() override;
    bool isBodyInactive() override;

private:
    bool getGroundContactPosAndNormal(sead::Vector3f* pos, sead::Vector3f* normal);
    bool getBgSensorGroundContact(sead::Vector3f* pos, sead::Vector3f* normal);
    ksys::phys::RigidBody* findBgSensorBody();

    void moveToResetPos() {
        mLocalPos = mResetPos;
        sead::Vector3f pos;
        pos.setMul(mActor->getMtx(), mLocalPos);
        updateBone(0.0f, pos, sead::Vector3f::ey);
    }

    /* 0xf8 */ bool mUseResetPos = false;
    /* 0xfc */ sead::Vector3f mResetPos{0, 0, 0};
};
KSYS_CHECK_SIZE_NX150(ClothReactionBgGround, 0x108);

/// Reacts to walls.
class ClothReactionWall : public ClothReactionSurfaceUnit {
public:
    struct Arg : ClothReactionSubUnit::Arg {
        f32 move_speed = 10.0f;
        f32 offset = 0.0f;
    };

    ClothReactionWall() {}

    bool init(ksys::act::Actor* actor, const Arg& arg) {
        if (!ClothReactionSubUnit::init(actor, arg))
            return false;
        mMoveSpeed = arg.move_speed;
        mOffset = arg.offset;
        return true;
    }

    void deactivate() override {
        mIsTouching = false;
        ClothReactionSubUnit::deactivate();
    }
    void resetBone() override;
    void calc() override;
};
KSYS_CHECK_SIZE_NX150(ClothReactionWall, 0xf8);

/// Reacts to attacks.
class ClothReactionDamage : public ClothReactionBoneUnit {
public:
    struct Arg : ClothReactionSubUnit::Arg {
        f32 speed = 0.1f;
        f32 active_time = 10.0f;
        sead::Vector3f reset_pos{0, 0, 0};
    };

    ClothReactionDamage() : ClothReactionBoneUnit() {}

    bool init(ksys::act::Actor* actor, const Arg& arg) {
        if (!ClothReactionSubUnit::init(actor, arg))
            return false;
        mActiveTime = arg.active_time;
        mSpeed = arg.speed;
        mResetPos = arg.reset_pos;
        return true;
    }

    void deactivate() override {
        mIsReacting = false;
        ClothReactionSubUnit::deactivate();
    }
    void resetBone() override;
    void calc() override;

    void start(const sead::Matrix34f& mtx, const sead::Vector3f& dir, const sead::Vector3f& vec);

private:
    /* 0x0e0 */ bool mIsReacting = false;
    /* 0x0e4 */ sead::Matrix34f mStartMtx = sead::Matrix34f::ident;
    /* 0x114 */ sead::Vector3f mVelocity{0, 0, 0};
    /* 0x120 */ sead::Vector3f _120{0, 0, 0};
    /* 0x12c */ ksys::Timer mTimer;
    /* 0x138 */ f32 mSpeed = 0.0f;
    /* 0x13c */ f32 mActiveTime = 0.0f;
    /* 0x140 */ sead::Vector3f mResetPos{0, 0, 0};
};
KSYS_CHECK_SIZE_NX150(ClothReactionDamage, 0x150);

/// Follows the player.
class ClothReactionPlayerMtx : public ClothReactionSubUnit {
public:
    ~ClothReactionPlayerMtx() override {
        if (mActor)
            mActor->removeBoneHandle(&mBoneHandle);
    }
    void resetBone() override;
    void calc() override;

    void unbindBoneHandle() {
        if (mActor)
            mActor->removeBoneHandle(&mBoneHandle);
    }

private:
    /* 0x38 */ BoneMtxHandle mBoneHandle;
};
KSYS_CHECK_SIZE_NX150(ClothReactionPlayerMtx, 0xd8);

/// Makes the cloth of an actor (such as a weapon) move.
class ClothReactionUnit {
public:
    static ClothReactionUnit* make(sead::Heap* heap, ksys::act::Actor* actor);

    virtual ~ClothReactionUnit() {
        if (mDamage)
            delete mDamage;
        if (mBgGround)
            delete mBgGround;
        if (mWall)
            delete mWall;
        if (mPlayerMtx)
            delete mPlayerMtx;
    }

    void unbindBoneHandles();
    void updateDamageReaction();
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
    bool init(sead::Heap* heap, ksys::act::Actor* actor);

    /* 0x08 */ ksys::act::Actor* mActor = nullptr;
    /* 0x10 */ ClothReactionDamage* mDamage = nullptr;
    /* 0x18 */ ClothReactionBgGround* mBgGround = nullptr;
    /* 0x20 */ ClothReactionWall* mWall = nullptr;
    /* 0x28 */ ClothReactionPlayerMtx* mPlayerMtx = nullptr;
};
KSYS_CHECK_SIZE_NX150(ClothReactionUnit, 0x30);

}  // namespace uking::act
