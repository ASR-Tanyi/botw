#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>
#include <math/seadMatrix.h>
#include <math/seadQuat.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <thread/seadAtomic.h>
#include <xlink2/xlink2HandleELink.h>
#include <xlink2/xlink2HandleSLink.h>
#include "Game/Actor/actMessageReceiver.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
class ActorLinkConstDataAccess;
}  // namespace ksys::act

namespace ksys::phys {
class RigidBody;
}

namespace uking {

class MagneComponent;

/// Manages the Magnesis rune.
// TODO: incomplete
class MagneMgr {
    SEAD_SINGLETON_DISPOSER(MagneMgr)
    MagneMgr();
    ~MagneMgr();

public:
    /// How the grabbed object pulls towards the target position.
    struct ForceParam {
        f32 damp;
        f32 velocity_rate;
    };

    /// Bounding box of the grabbed object.
    struct GrabbedBox {
        sead::Vector3f center;
        sead::Vector3f half_extents;
        sead::Quatf rotation;
    };
    KSYS_CHECK_SIZE_NX150(GrabbedBox, 0x28);

    /// State of the object that is being held. This is updated by its MagneComponent.
    struct GrabState {
        /// Properties of a rigid body before it was grabbed.
        struct BodyParam {
            enum : u32 { CharStandingAllowed = 0x40 };

            f32 gravity_factor = 0.0f;
            f32 friction_scale = 1.0f;
            f32 restitution_scale = 1.0f;
            sead::BitFlag32 flags;
        };

        /// The side of the object that faces the player.
        enum class Side : s32 {
            Back = 0,
            Front = 1,
            Left = 2,
            Right = 3,
        };

        GrabState();

        /* 0x000 */ sead::SafeArray<BodyParam, 16> body_params;
        /* 0x100 */ act::MessageReceiverMagneFollowRatio follow_ratio_receiver;
        /* 0x138 */ xlink2::HandleELink marker_ground_handle;
        /* 0x148 */ xlink2::HandleELink marker_line_1_handle;
        /* 0x158 */ xlink2::HandleELink marker_line_2_handle;
        /* 0x168 */ xlink2::HandleSLink moving_sound_handle;
        /* 0x178 */ sead::Vector3f actor_velocity = sead::Vector3f::zero;
        /* 0x184 */ s32 fast_sound_timer = 0;
        /* 0x188 */ Side side = Side::Back;
        /* 0x18c */ sead::Vector3f linear_velocity = sead::Vector3f::zero;
        /* 0x198 */ sead::Matrix33f rotation;
        /* 0x1bc */ f32 force_ratio = 0.0f;
        /* 0x1c0 */ f32 follow_ratio = 1.0f;
    };
    KSYS_CHECK_SIZE_NX150(GrabState, 0x1c8);

    // 0x00000071009059d4
    bool isMagneGrabbing() const;
    // 0x00000071009059ec
    void acquireGrabbedActor(ksys::act::ActorLinkConstDataAccess* accessor);
    // 0x0000007100905b34
    bool isMagneGrabCancelRequested() const;
    // 0x0000007100905b4c
    bool isInMagneForceRadius(const sead::Vector3f& pos) const;
    // 0x0000007100905c38
    const sead::Vector3f& getMagneForcePos() const;
    // 0x0000007100905c54
    void notifyMagneGrabbed();
    // 0x0000007100905c70
    void requestCancelMagneGrab();
    // 0x0000007100905c8c
    void forceOffMagneGrabbed();
    // 0x0000007100905cec
    void getMagneForceDampAndVelRate(ForceParam* param) const;
    // 0x0000007100905d34
    f32 getObjectTerror() const;
    // 0x0000007100905d44
    bool isMagneTargetActor(ksys::act::Actor* actor) const;
    // 0x0000007100905d68
    void setGrabbedTargetPos(const sead::Vector3f& pos);
    // 0x0000007100905d8c
    void setGrabbedBox(const GrabbedBox& box);
    // 0x0000007100905de0
    void setGrabbedBodyKeyframed(bool keyframed);
    // 0x0000007100905e00
    void acquireMagneForceActor(ksys::act::ActorLinkConstDataAccess* accessor);
    // 0x0000007100905f9c
    void setMagneConnectEffectMtx(const sead::Matrix34f& mtx, f32 length);

    ksys::act::BaseProcLink& getGrabbedActorLink() { return mGrabbedActor; }
    ksys::act::BaseProcLink& getTargetActorLink() { return mTargetActor; }
    GrabState& getGrabState() { return mGrabState; }
    bool isGrabbedComponent(const MagneComponent* c) const { return mGrabbedComponent == c; }
    sead::Atomic<MagneComponent*>& getGrabbedComponent() { return mGrabbedComponent; }

private:
    /* 0x020 */ GrabbedBox mGrabbedBox;
    /* 0x048 */ xlink2::HandleELink mConnectEffectHandle;
    // TODO: figure out what this is
    /* 0x058 */ u8 _58[0xa8 - 0x58];
    /* 0x0a8 */ ksys::act::BaseProcLink mGrabbedActor;
    /* 0x0b8 */ ksys::act::BaseProcLink mForceActor;
    /* 0x0c8 */ ksys::act::BaseProcLink mTargetActor;
    // These are double buffered.
    /* 0x0d8 */ sead::SafeArray<bool, 2> mIsGrabbing;
    /* 0x0dc */ sead::SafeArray<sead::Vector3f, 2> mForcePos;
    /* 0x0f4 */ sead::SafeArray<f32, 2> mForceRadius;
    /* 0x0fc */ sead::SafeArray<bool, 2> mIsGrabCancelRequested;
    /* 0x0fe */ sead::SafeArray<bool, 2> mIsForceOffRequested;
    /* 0x100 */ sead::Vector3f mGrabbedTargetPos;
    /* 0x10c */ sead::Vector3f mTargetPos;
    /* 0x118 */ u8 _118[0x124 - 0x118];
    /* 0x124 */ ForceParam mForceParam;
    /* 0x12c */ u32 _12c;
    /* 0x130 */ f32 mMaxForceRange;
    /* 0x134 */ f32 mObjectTerror;
    /* 0x138 */ f32 _138;
    /* 0x13c */ s32 _13c;
    /* 0x140 */ s32 mTargetActorId;
    /* 0x144 */ s32 mWriteIdx;
    /* 0x148 */ s32 mReadIdx;
    /* 0x150 */ GrabState mGrabState;
    /* 0x318 */ sead::Atomic<MagneComponent*> mGrabbedComponent;
    /* 0x320 */ ksys::phys::RigidBody* mTargetBody;
    /* 0x328 */ u8 _328[0x332 - 0x328];
};
KSYS_CHECK_SIZE_NX150(MagneMgr, 0x338);

/// @param body Optional
// 0x00000071009059fc
bool isMetalRigidBody(ksys::phys::RigidBody* body);

}  // namespace uking
