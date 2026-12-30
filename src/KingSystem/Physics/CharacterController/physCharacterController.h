#pragma once

#include <container/seadBuffer.h>
#include <math/seadMatrix.h>
#include <math/seadQuat.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadEnum.h>
#include "KingSystem/Physics/CharacterController/physCharacterControllerRigidBody.h"
#include "KingSystem/Physics/physDefines.h"

class hkpCharacterContext;
struct hkpCharacterInput;
class hkpCharacterStateManager;
class hkpSurfaceInfo;

namespace ksys::phys {

class CharacterControllerContactListener;
class CharacterFormSet;
class CharacterRigidBody;
class CharacterRigidBodyListener;
class CharacterStateFlying;
class CharacterStateInAir;
class CharacterStateOnGround;
class CollisionInfo;
class ContactPointInfo;
class MaterialMask;
class SystemGroupHandler;
class UserTag;

/// See hkpCharacterStateType.
// clang-format off
SEAD_ENUM(CharacterState, OnGround, Jumping, InAir, Climbing, Flying)
// clang-format on

class CharacterController {
public:
    class Callback {
    public:
        virtual void invoke(CharacterController* controller) = 0;
    };

    struct InitArg {
        f32 mass = 100.0;
        f32 _4 = 1.0;
        f32 volume = 1.0;
        s32 initial_state = CharacterState::Jumping;
        sead::Matrix34f transform = sead::Matrix34f::ident;
        /// In degrees.
        f32 max_slope_angle = 75.0;
        f32 _44 = 0.0;
        /// If this is null, capsules will be used.
        CharacterFormSet* form_set = nullptr;
        ContactLayer layer = ContactLayer::EntityNPC;
        GroundHit ground_hit = GroundHit::HitAll;
        SystemGroupHandler* group_handler = nullptr;
        bool _60 = false;
    };

    // 0x0000007100f5dc84
    static CharacterController* make(const InitArg& arg, const sead::SafeString& name,
                                     sead::Heap* heap);

    virtual ~CharacterController();
    virtual f32 getVolume();

    /// Removes all bodies from the world and deletes the controller.
    void destroy();

    void clearNoCharStandingOn(bool clear);
    void sub_7100F5E754(bool on);
    void clearEntityMotionFlag10(bool clear);
    void setMoveSpeed(f32 speed);
    void sub_7100F5E850(f32 value);
    void sub_7100F5E864(bool a1);
    /// Updates the flags that depend on the current form.
    void updateFormFlags();
    void sub_7100F5E938(bool on);
    bool isAddedToWorld() const;
    void setScale(f32 scale);
    void addToWorld();
    void removeFromWorld();
    /// Returns true if the system has finished removing all bodies from the world.
    bool removeFromWorldAndResetLinks();
    void setUserTag(UserTag* tag);
    UserTag* getUserTag() const;
    void setSystemGroupHandler(SystemGroupHandler* handler);
    void setFrontDir(const sead::Vector3f& dir);
    void sub_7100F5EDD8(f32 value);
    void sub_7100F5EDE0(f32 value);
    void setUpDir(const sead::Vector3f& dir);
    sead::Vector3f getHavokUpDir() const;
    void setGravity(const sead::Vector3f& gravity);
    void setGravityFactor(f32 factor);
    void setMaxFallSpeedMaybe(f32 speed);
    void setMaxForce(f32 force);
    void sub_7100F5EEE0(f32 value);
    f32 sub_7100F5EEE8() const;
    void setTimeScaleMaybe(f32 scale);
    f32 getTimeScaleMaybe() const;
    f32 getMoveSpeed() const;
    void sub_7100F5EF08(bool on);
    void sub_7100F5EF30(f32 scale);

    /// Returns the radius of the current form.
    f32 getRadius1() const;
    f32 getRadius2() const;
    f32 sub_7100F5EFD8() const;
    f32 sub_7100F5F000() const;
    const sead::Vector3f& getFootPos() const;
    f32 sub_7100F5F050() const;
    f32 sub_7100F5F058() const;
    void sub_7100F5F060(const sead::Vector3f& value);
    void sub_7100F5F07C(f32 value);
    bool isSlidingMaybe() const;
    CharacterState getState() const;
    f32 sub_7100F5F100() const;
    bool sub_7100F5F128() const;
    const sead::Vector3f& sub_7100F5F134() const;
    const sead::Vector3f& sub_7100F5F140() const;
    bool sub_7100F5F14C() const;
    /// @param normal [out] Optional
    /// @return false if there is no ground.
    bool getGroundNormal(sead::Vector3f* normal) const;
    bool sub_7100F5F264() const;
    bool changeFormMaybe(s32 form);
    bool changeForm(s32 form, bool force);
    void changeState(CharacterState state);

    void getLinearVelocity(sead::Vector3f* velocity) const;
    sead::Vector3f getLinearVelocity() const {
        sead::Vector3f velocity;
        getLinearVelocity(&velocity);
        return velocity;
    }
    void updateMotionTypeRelatedFlags();
    void triggerScheduledMotionTypeChange();

    void getPosition(sead::Vector3f* pos) const;
    sead::Vector3f getPosition() const {
        sead::Vector3f pos;
        getPosition(&pos);
        return pos;
    }

    void setLinearVelocity(const sead::Vector3f& velocity);
    /// See RigidBody::changePositionAndRotation.
    void changePositionAndRotation(const sead::Matrix34f& mtx);
    void setAngularVelocity(const sead::Vector3f& velocity);
    void computeLinearVelocity(sead::Vector3f* velocity, const sead::Vector3f& target_pos) const;
    void computeVelocities(sead::Vector3f* linear_velocity, sead::Vector3f* angular_velocity,
                           const sead::Matrix34f& mtx) const;
    /// See RigidBody::changePosition.
    void changePosition(const sead::Vector3f& pos);
    /// See RigidBody::changeRotation.
    void changeRotation(const sead::Matrix34f& mtx);
    void changeRotation(const sead::Quatf& rotation);
    /// Rotates the controller around the Y axis.
    void changeRotation(const sead::Vector3f& front_dir);
    void changeRotationFromUpDir(const sead::Vector3f& up_dir, bool use_front_dir);
    /// Computes the angular velocity that is needed for changing the up direction.
    /// @param use_front_dir Whether to use the front direction of the controller instead of the
    ///                      current rotation of the body.
    void computeAngularVelocityFromUpDir(sead::Vector3f* velocity, const sead::Vector3f& up_dir,
                                         bool use_front_dir) const;
    /// Has no effect when the character is on the ground.
    void addLinearVelocityInAir(const sead::Vector3f& velocity);

    void setMassDirectly(f32 mass);
    f32 getMassDirectly() const;
    void setMass(f32 mass);
    f32 getMass() const;
    void sub_7100F60398(const sead::Vector3f& impulse);
    void sub_7100F603F8(const sead::Vector3f& impulse);
    void sub_7100F60458();

    void setPosition(const sead::Vector3f& pos);
    void setTransform(const sead::Matrix34f& mtx);
    void sub_7100F6059C();
    void setTransformOffset(const sead::Vector3f& offset);

    void enableContactLayer(ContactLayer layer);
    void setContactAll();
    void disableContactLayer(ContactLayer layer);
    void setContactNone();

    void setFixedAndPreserveImpulse(Fixed fixed, MarkLinearVelAsDirty mark_linear_vel_as_dirty);
    void resetFrozenState();
    void setUseSystemTimeFactor(bool use);
    bool isUsingSystemTimeFactor() const;
    void clearFlag400000(bool clear);
    void setEntityMotionFlag200(bool set);
    const sead::Vector3f& sub_7100F609C0() const;
    const MaterialMask& getGroundMaterialMaskMaybe() const;
    u32 sub_7100F609D8() const;
    void setFixed(Fixed fixed, PreserveVelocities preserve_velocities);
    void sub_7100F60AE0();
    void sub_7100F60E80(bool on);
    RigidBody* getRigidBody() const;

    /// Returns the velocity that is needed for jumping to the specified height.
    void calcJumpVelocity(sead::Vector3f* velocity, f32 height) const;
    void getTransform(sead::Matrix34f* mtx) const;
    /// Returns the transform with an additional offset. See setTransformOffset.
    void getTransformWithOffset(sead::Matrix34f* mtx) const;
    /// @return the direction opposite to gravity.
    sead::Vector3f getUpDir() const {
        sead::Vector3f up = -getGravity();
        if (up.normalize() < sead::Mathf::epsilon())
            up = sead::Vector3f::ey;
        return up;
    }
    // 0x0000007100f62790
    void sub_7100F62790(void* contact);

    void sub_7100F62B70(f32 value);
    f32 sub_7100F62B78() const;
    const sead::Vector3f& sub_7100F62B80() const;
    void sub_7100F62B88(const sead::Vector3f& value);
    void sub_7100F62BA4(f32 value);
    bool sub_7100F62BB0();
    bool sub_7100F62BB8();
    void sub_7100F62BC0(bool fixed);

    void setMaxImpulse(f32 max);
    f32 getMaxImpulse() const;
    void clearEntityMotionFlag4(bool clear);
    bool isEntityMotionFlag4Off() const;
    void setEntityMotionFlag8(bool set);
    bool isEntityMotionFlag10Off() const;
    void setColImpulseScale(f32 scale);
    f32 getColImpulseScale() const;
    void setCenterOfMassInLocal(const sead::Vector3f& center);
    void getCenterOfMassInLocal(sead::Vector3f* center) const;

    bool getFormRadiusMaybe(f32* radius, s32 form_idx) const;
    bool sub_7100F62EC0(f32* value, s32 form_idx) const;
    bool getFormFootPos(sead::Vector3f* pos, s32 form_idx) const;
    f32 getScaleMaybe() const;
    /// @return false if the shape is not a capsule.
    bool getFormCapsuleInfo(f32* radius, f32* max_y, s32 form_idx) const;
    /// @return false if the shape is not a capsule.
    bool getFormCapsuleVertices(f32* radius, sead::Vector3f* vertex_a, sead::Vector3f* vertex_b,
                                s32 form_idx) const;
    /// All out parameters are optional.
    /// @return false if the shape is not a CharacterPrismShape.
    bool getFormPrismInfo(f32* radius, f32* end_vertex_distance, f32* ring1_distance,
                          f32* ring0_distance, sead::Vector3f* offset, s32 form_idx) const;

    void registerOnGroundState(CharacterStateOnGround* state);
    void setWallPlane(const sead::Vector3f& point, const sead::Vector3f& normal);
    void sub_7100F631B8(bool on);
    bool sub_7100F631CC() const;
    void sub_7100F631E0(bool on);
    bool sub_7100F631EC() const;
    void sub_7100F631F4(bool on);
    bool sub_7100F63210() const;
    void sub_7100F6321C(bool on);
    void sub_7100F632AC(const sead::Vector3f& value);
    const sead::Vector3f& sub_7100F63304() const;
    /// Registers or unregisters the controller in the physics system.
    void setRegistered(bool registered);
    bool sub_7100F63370() const;
    bool sub_7100F6337C() const;
    bool sub_7100F63388(bool a1, s32 a2);
    void getSurfaceVelocity(sead::Vector3f* velocity) const;
    void sub_7100F63554(bool a1);
    bool sub_7100F63590() const;
    bool isAddingBodyToWorld() const;
    void getAngularVelocity(sead::Vector3f* velocity) const;
    const RigidBodyAccessor& getRigidBodyAccessor() const;
    void setContactPointInfo(ContactPointInfo* info);
    ContactPointInfo* getContactPointInfo1() const;
    ContactPointInfo* getContactPointInfo() const;
    void setCollisionInfo(CollisionInfo* info);
    CollisionInfo* getCollisionInfo() const;
    void setFormBodyCollisionInfo(CollisionInfo* info);
    CollisionInfo* getFormBodyCollisionInfo() const;
    void setMagneMassScalingFactor(f32 factor);
    void sub_7100F636B0(bool a1);
    bool sub_7100F636EC() const;
    void sub_7100F63700(bool off);

    const sead::Vector3f& getFrontDir() const { return mFrontDir; }
    const sead::Vector3f& getGravity() const { return mGravity; }
    f32 getGravityFactor() const { return mGravityFactor; }
    bool isInWaterMaybe() const { return mFlags2.isOn(4); }
    f32 getDepthInWater() const { return mDepthInWater; }
    s32 getFormIdxMaybe() const { return mFormIdxMaybe; }
    CharacterFormSet* getFormSet() const { return mFormSet; }
    void setWaterEffectiveHeight(f32 height) { mWaterEffectiveHeight = height; }
    void setWaterFlowEffectiveRate(f32 rate) { mWaterFlowEffectiveRate = rate; }
    void setWaterAttnEffectiveRate(f32 rate) { mWaterAttnEffectiveRate = rate; }
    void setWaterBuoyancyScale(f32 scale) { mWaterBuoyancyScale = scale; }
    void setForceFallCliffEdge(bool on) { _118.change(0x4000, on); }
    void setWaterEffectEnabled(bool on) { _118.change(8, on); }
    CharacterControllerRigidBody* getControllerRigidBody() const { return mRigidBody; }
    sead::BitFlag32& getFlags118() { return _118; }
    // TODO: rename
    bool isFlag2On() const { return mFlags.isOn(2); }
    bool isFlag800On() const { return mFlags.isOn(0x800); }
    bool isFlags1400On() const { return mFlags.isOnAll(0x1400); }
    const sead::Vector3f& get278() const { return _278; }

private:
    /// Returns the body that is currently in the physics world.
    RigidBody* getActiveBody() const { return _118.isOn(0x10000) ? mFormBody : mRigidBody; }

    // 0x0000007100f5f774
    void setLinearVelocity(const sead::Vector3f& velocity, bool update_front_dir, bool scale);
    // 0x0000007100f60c58
    void updateInput(hkpCharacterInput* input, hkVector4f* a2);
    /// Assumes that the character is standing on a flat surface.
    void resetSurfaceNormal();
    void sub_7100F624AC(const hkpSurfaceInfo& surface_info);

    /* 0x008 */ CharacterControllerRigidBody* mRigidBody;
    /* 0x010 */ CharacterRigidBody* mCharacterRigidBody;
    /* 0x018 */ hkpCharacterStateManager* mStateManager;
    /* 0x020 */ hkpCharacterInput* mInput;
    /* 0x028 */ hkpCharacterContext* mContext;
    /* 0x030 */ CharacterFormSet* mFormSet;
    /* 0x038 */ CharacterRigidBodyListener* mListener;
    /* 0x040 */ CharacterControllerContactListener* mContactListener;
    /* 0x048 */ CharacterStateOnGround* mOnGroundState;
    /* 0x050 */ CharacterStateInAir* mInAirState;
    /* 0x058 */ CharacterStateFlying* mFlyingState;
    /* 0x060 */ f32 mMoveSpeed;
    /* 0x064 */ sead::Vector3f mFrontDir;
    /* 0x070 */ sead::Vector3f mGravity;
    /* 0x07c */ sead::Vector3f mGravityDir;
    /* 0x088 */ sead::Vector3f _88;
    /* 0x094 */ sead::Vector3f _94;
    /* 0x0a0 */ sead::Matrix34f mTransformOffset;
    /* 0x0d0 */ f32 mSlideSpeedMaybe;
    /* 0x0d4 */ sead::Vector3f mSlideDirMaybe;
    /* 0x0e0 */ sead::Vector3f _e0;
    /* 0x0ec */ sead::Vector3f _ec;
    /* 0x0f8 */ f32 _f8;
    /* 0x0fc */ f32 _fc;
    /* 0x100 */ f32 _100;
    /* 0x104 */ f32 mMaxFallSpeedMaybe;
    /* 0x108 */ f32 _108;
    /* 0x10c */ f32 _10c;
    /* 0x110 */ f32 mGravityFactor;
    /* 0x114 */ sead::BitFlag16 mFlags;
    /* 0x116 */ sead::BitFlag16 mFlags2;
    /* 0x118 */ sead::BitFlag32 _118;
    /* 0x11c */ f32 _11c;
    /* 0x120 */ sead::Vector3f _120;
    /* 0x12c */ bool _12c;
    /* 0x130 */ f32 _130;
    /* 0x134 */ f32 mTimeScaleMaybe;
    /* 0x138 */ f32 mMass;
    /* 0x13c */ u8 _13c[0x140 - 0x13c];
    /* 0x140 */ f32 mWaterEffectiveHeight;
    /* 0x144 */ f32 _144;
    /* 0x148 */ f32 _148;
    /* 0x14c */ f32 mWaterBuoyancyScale;
    /* 0x150 */ f32 mWaterFlowEffectiveRate;
    /* 0x154 */ f32 mWaterAttnEffectiveRate;
    /// In degrees.
    /* 0x158 */ f32 mMaxSlopeAngle;
    /* 0x15c */ f32 _15c;
    /* 0x160 */ f32 _160;
    /* 0x164 */ f32 _164;
    /* 0x168 */ f32 _168;
    /* 0x16c */ f32 _16c;
    /* 0x170 */ sead::Vector3f _170;
    /* 0x17c */ u8 _17c[0x210 - 0x17c];
    /* 0x210 */ f32 mDepthInWater;
    /* 0x214 */ f32 _214;
    /* 0x218 */ f32 mScaleMaybe;
    /* 0x21c */ f32 _21c;
    /* 0x220 */ f32 _220;
    /* 0x224 */ s32 mFormIdxMaybe;
    /* 0x228 */ sead::Vector3f _228;
    /* 0x238 */ u64 _238;
    /* 0x240 */ u8 _240[0x250 - 0x240];
    /* 0x250 */ Callback* mContactNoneCallback;
    /* 0x258 */ Callback* mWarpCallback;
    /* 0x260 */ u8 _260[0x278 - 0x260];
    /* 0x278 */ sead::Vector3f _278;
    /* 0x288 */ sead::Buffer<RigidBody*> mFormBodies;
    /* 0x298 */ RigidBody* mFormBody;
};

}  // namespace ksys::phys
