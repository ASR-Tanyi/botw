#pragma once

#include <basis/seadTypes.h>
#include <container/seadStrTreeMap.h>
#include <hostio/seadHostIONode.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Physics/Ragdoll/physRagdollConfig.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace ksys::phys {

class ContactPointInfo;
class RagdollInstance;
class RigidBody;

/// Applies the impulses of an attack to a ragdoll.
// The name is a guess.
class RagdollImpulseHelper final : public sead::hostio::Node {
public:
    struct Arg {
        /// The name of the impulse info in the ragdoll config list.
        sead::FixedSafeString<64> name{""};
        s32 level = 0;
        /// The part that was hit (or -1 to choose it automatically).
        s32 part_idx = -1;
        sead::Matrix34f actor_mtx = sead::Matrix34f::ident;
        sead::Matrix34f source_mtx = sead::Matrix34f::ident;
        sead::Vector3f impulse = sead::Vector3f::zero;
        f32 blow_scale = 1.0f;
        sead::Vector3f pos = sead::Vector3f::zero;
        bool _dc = false;
        bool is_blow = false;
        /// Whether to use the impulse and the position instead of the contact points.
        bool use_impulse = false;
    };

    RagdollImpulseHelper();

    bool init(act::Actor* actor, RagdollInstance* ragdoll, sead::Heap* heap);
    void finalize();
    void setContactPointInfo(ContactPointInfo* info);
    void start(const Arg* arg);

    const sead::Vector3f& getImpulseDir() const { return mImpulseDir; }
    f32 getSpeed() const { return mSpeed; }
    bool isStarted() const { return mIsStarted; }
    void setStarted(bool started) { mIsStarted = started; }

private:
    using ConfigMap = sead::StrTreeMap<64, const RagdollConfig*>;

    struct Context {
        RagdollInstance* ragdoll;
        ContactPointInfo* contact_point_info;
        const RagdollConfig::PartImpulseInfo* impulse_info;
        Arg arg;
        bool rotate_fixed_impulses;
        /// Rotation from the direction of the actor to the direction of the attack.
        sead::Matrix33f rotation;
        s32 impact_idx;
        f32 impulse_power;
        f32 impulse_use_rate;
    };

    sead::Matrix33f calcAttackRotation(const sead::Matrix33f& source_mtx,
                                       const sead::Matrix33f& actor_mtx) const;
    s32 getHitPartIdx(ContactPointInfo* info, RagdollInstance* ragdoll) const;
    void applyReceivedImpulse(Context* context);
    void applyFixedImpulses(Context* context);
    void applyDividedImpulse(RagdollInstance* ragdoll, RigidBody* body,
                             const sead::Vector3f& impulse, const sead::Vector3f& point, f32 rate,
                             bool linear);

    void applyLinearImpulseWithRate(RigidBody* body, const sead::Vector3f& impulse, f32 rate);
    void applyPointImpulseWithRate(RigidBody* body, const sead::Vector3f& impulse,
                                   const sead::Vector3f& point, f32 rate);

    /* 0x08 */ ConfigMap mConfigs;
    /* 0x28 */ ConfigMap _28;
    /* 0x48 */ const RagdollConfig* mConfig = nullptr;
    /* 0x50 */ sead::FixedSafeString<64> mName;
    /* 0xa8 */ RagdollInstance* mRagdoll = nullptr;
    /* 0xb0 */ ContactPointInfo* mContactPointInfo = nullptr;
    /* 0xb8 */ sead::Vector3f mTotalImpulse{0, 0, 0};
    /* 0xc4 */ sead::Vector3f mImpulseDir{0, 0, 0};
    /* 0xd0 */ f32 mImpulseMagnitude = 0;
    /* 0xd4 */ f32 mSpeed = 0;
    /// Average height of the points where the impulse was applied.
    /* 0xd8 */ f32 mImpulseHeight = 0;
    /* 0xdc */ bool mIsStarted = false;
    /* 0xe0 */ f32 mUpperLimitHeight = 0;
    /* 0xe4 */ f32 mLowerLimitHeight = 0;
};
KSYS_CHECK_SIZE_NX150(RagdollImpulseHelper, 0xe8);

}  // namespace ksys::phys
