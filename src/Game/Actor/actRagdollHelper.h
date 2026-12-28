#pragma once

#include <basis/seadTypes.h>
#include <heap/seadHeap.h>
#include <math/seadBoundBox.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include <prim/seadTypedBitFlag.h>
#include "Game/Actor/actRefPosVibrateCheck.h"
#include "KingSystem/Utils/Types.h"

namespace gsys {
struct BoneAccessKey;
}

namespace ksys::act {
class Actor;
}

namespace ksys::phys {
class RagdollImpulseHelper;
}

namespace uking::act {

/// Information about the damage that causes a ragdoll reaction.
struct RagdollDamageInfo {
    explicit RagdollDamageInfo(bool is_partial_) : is_partial(is_partial_) {}

    sead::Matrix34f source_mtx = sead::Matrix34f::ident;
    /// Selects the impulse info in the ragdoll config list.
    s32 attack_type = -1;
    s32 damage_type = -1;
    s32 dir_type = -1;
    s32 power = 0;
    sead::Vector3f impulse = sead::Vector3f::zero;
    sead::Vector3f pos = sead::Vector3f::zero;
    f32 _58 = 1.0f;
    bool _5c = false;
    bool is_attacker_source = false;
    bool is_in_air = false;
    bool _5f = false;
    /// Whether to always use the strongest impulse.
    bool use_max_level = false;
    bool is_head_shot = false;
    bool is_silent_kill = false;
    bool is_partial;
};
KSYS_CHECK_SIZE_NX150(RagdollDamageInfo, 0x64);

/// Controls the ragdoll of an actor.
class RagdollHelper {
public:
    explicit RagdollHelper(ksys::act::Actor* actor) : mActor(actor) {}

    bool init(sead::Heap* heap);
    void finalize();
    void setArmBodiesNoHit(bool no_hit);
    void setupBodies();

    void startBlowFromDamage(const RagdollDamageInfo* info);
    void startPartialFromDamage(const RagdollDamageInfo* info);
    bool isFullyActive() const;
    bool removeFromWorldAndResetLinks();
    void calcBlend();
    void end();
    void start();

    bool isFullyActiveWithImpulseHelper() const;
    void getBoneMtxAlignedToGround(sead::Matrix34f* mtx, const sead::SafeString& bone_name) const;
    bool hasContactPoints() const;
    void enableFrozenPlayerContact();
    void disableFrozenPlayerContact();
    bool getBoneMtxWithCustomYAxis(sead::Matrix34f* mtx, const gsys::BoneAccessKey& bone_key,
                                   const sead::Vector3f& y_axis) const;
    void getImpulseValuesMaybe(sead::Vector3f* values) const;
    f32 getImpulseTimeSecMaybe() const;
    bool isAtRest() const;
    bool isMovingWithTimerExpiredMaybe() const;
    void updateVibrateCheckRefPos(const sead::SafeString& bone_name);
    bool sub_71006EE274() const;
    void updateDamageIdx(const sead::SafeString& name);
    void setFrictionScaleMaybe(f32 scale);
    void resetFrictionScaleMaybe();

    bool hasImpulseHelper() const { return mImpulseHelper != nullptr; }

private:
    enum class BlendState {
        Invalid = -1,
        Active = 0,
        /// The affected part is blended back to the animation. (In the case of a full ragdoll, all
        /// of the bones are.)
        BlendOut = 1,
        BlendIn = 2,
        End = 3,
    };

    enum class Flag : u8 {
        /// Set while the ragdoll must collide with the player (because the actor is frozen).
        FrozenPlayerContact = 1 << 0,
        ArmBodiesNoHit = 1 << 6,
        /// Set while a part of the ragdoll collides with the player.
        PartialPlayerContact = 1 << 7,
    };

    void startFull();
    bool isFullyActiveImpl() const;
    bool isPartialRagdoll() const;
    f32 calcBlendRate() const;
    bool getBoneMtx(sead::Matrix34f* mtx, s32 bone_idx, const sead::Vector3f& y_axis) const;

    /* 0x00 */ ksys::act::Actor* mActor;
    /* 0x08 */ ksys::phys::RagdollImpulseHelper* mImpulseHelper = nullptr;
    /* 0x10 */ RefPosVibrateCheck mVibrateCheck;
    /* 0xb8 */ f32 mBlendTimer = 0;
    /* 0xbc */ s32 mImpulseLevel = 4;
    /* 0xc0 */ BlendState mBlendState = BlendState::Invalid;
    /* 0xc4 */ s32 mBlendFrames = 0;
    /* 0xc8 */ s32 mPartialIdx = -1;
    /* 0xcc */ s32 mCurrentPartialIdx = -1;
    /* 0xd0 */ bool _d0 = false;
    /* 0xd1 */ bool _d1 = false;
    /* 0xd2 */ sead::TypedBitFlag<Flag, u8> mFlags;
};
KSYS_CHECK_SIZE_NX150(RagdollHelper, 0xd8);

}  // namespace uking::act
