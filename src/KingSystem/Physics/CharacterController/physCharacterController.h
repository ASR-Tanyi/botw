#pragma once
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadEnum.h>
#include "KingSystem/Physics/physDefines.h"

namespace ksys::phys {

class ContactPointInfo;
class RigidBody;
class UserTag;

/// See hkpCharacterStateType.
// clang-format off
SEAD_ENUM(CharacterState, OnGround, Jumping, InAir, Climbing, Flying)
// clang-format on

class CharacterController {
public:
    bool sub_7100F5E954();
    void sub_7100F5EC30();
    void sub_7100F5EC44();
    // 0x0000007100f5e7f0
    void setMoveSpeed(f32 speed);
    // 0x0000007100f5ef00
    f32 getMoveSpeed() const;
    // 0x0000007100f5edbc
    void setFrontDir(const sead::Vector3f& dir);
    const sead::Vector3f& getFrontDir() const { return mFrontDir; }
    // 0x0000007100f5ee1c
    void setGravity(const sead::Vector3f& gravity);
    // 0x0000007100f5f598
    void getLinearVelocity(sead::Vector3f* velocity) const;
    // 0x0000007100f635bc
    void getAngularVelocity(sead::Vector3f* velocity) const;
    sead::Vector3f getLinearVelocity() const {
        sead::Vector3f velocity;
        getLinearVelocity(&velocity);
        return velocity;
    }
    // 0x0000007100f5fc8c
    void setRotationMaybe(const sead::Matrix34f& mtx);
    void sub_7100F62B70(f32 value);
    f32 sub_7100F62B78() const;
    /// @return false if there is no ground.
    bool sub_7100F5F234(sead::Vector3f* normal);
    void sub_7100F5F458(CharacterState state);
    void sub_7100F5F6FC(const sead::Vector3f& velocity);
    void sub_7100F5F938(const sead::Matrix34f& mtx);
    void sub_7100F5FB24(const sead::Vector3f& velocity);
    void sub_7100F5FBE0(const sead::Vector3f& pos);
    void sub_7100F60398(const sead::Vector3f& impulse);
    void sub_7100F60464(const sead::Vector3f& pos);
    void sub_7100F60500(const sead::Matrix34f& mtx);
    void sub_7100F605F0();
    void sub_7100F60604();
    // 0x0000007100f6059c
    void sub_7100F6059C();
    void sub_7100F60AE0();
    void enableContactLayer(ContactLayer);
    void disableContactLayer(ContactLayer);
    // 0x0000007100f62d3c
    void setEntityMotionFlag8(bool set);
    // 0x0000007100f5eda8
    UserTag* getUserTag() const;

    // 0x0000007100f5e754
    void sub_7100F5E754(bool on);
    // 0x0000007100f5e764
    void clearEntityMotionFlag10(bool clear);
    // 0x0000007100f5edd8
    void sub_7100F5EDD8(f32 value);
    // 0x0000007100f5ede0
    void sub_7100F5EDE0(f32 value);
    // 0x0000007100f5ede8
    void sub_7100F5EDE8(const sead::Vector3f& dir);
    // 0x0000007100f5ef08
    void sub_7100F5EF08(bool on);
    // 0x0000007100f5f0a4
    bool isSlidingMaybe() const;
    // 0x0000007100f5f0e4
    CharacterState getState() const;
    // 0x0000007100f5f270
    bool changeFormMaybe(s32 form);
    // 0x0000007100f5f128
    bool sub_7100F5F128() const;
    // 0x0000007100f5f134
    const sead::Vector3f& sub_7100F5F134() const;
    // 0x0000007100f5f140
    const sead::Vector3f& sub_7100F5F140() const;
    // 0x0000007100f5f14c
    bool sub_7100F5F14C() const;
    // 0x0000007100f609c0
    const sead::Vector3f& sub_7100F609C0() const;
    // 0x0000007100f5f6e0
    void getPosition(sead::Vector3f* pos) const;
    sead::Vector3f getPosition() const {
        sead::Vector3f pos;
        getPosition(&pos);
        return pos;
    }
    // 0x0000007100f626cc
    void getTransform(sead::Matrix34f* mtx) const;
    /// @return the direction opposite to gravity.
    sead::Vector3f getUpDir() const {
        sead::Vector3f up = -getGravity();
        if (up.normalize() < sead::Mathf::epsilon())
            up = sead::Vector3f::ey;
        return up;
    }

    // 0x0000007100f61a34
    RigidBody* getRigidBody() const;
    // 0x0000007100f60458
    void sub_7100F60458();
    // 0x0000007100f62bb0
    bool sub_7100F62BB0();
    // 0x0000007100f62bb8
    bool sub_7100F62BB8();
    // 0x0000007100f62c14
    void setMaxImpulse(f32 max);
    // 0x0000007100f62ca8
    void clearEntityMotionFlag4(bool clear);
    // 0x0000007100f631e0
    void sub_7100F631E0(bool on);
    // 0x0000007100f63388
    void sub_7100F63388(bool a1, s32 a2);
    // 0x0000007100f63554
    void sub_7100F63554(bool a1);
    // 0x0000007100f636b0
    void sub_7100F636B0(bool a1);

    // 0x0000007100f5eee0
    void sub_7100F5EEE0(f32 value);
    // 0x0000007100f6337c
    bool sub_7100F6337C() const;
    // 0x0000007100f635e4
    ContactPointInfo* getContactPointInfo() const;

    const sead::Vector3f& getGravity() const { return mGravity; }
    f32 getGravityFactor() const { return mGravityFactor; }
    // 0x0000007100f5eeb8
    void setGravityFactor(f32 factor);
    bool isInWaterMaybe() const { return mFlags2.isOn(4); }
    f32 getDepthInWater() const { return mDepthInWater; }
    s32 getFormIdxMaybe() const { return mFormIdxMaybe; }
    // 0x0000007100f62e74
    bool getFormRadiusMaybe(f32* radius, s32 form_idx) const;
    sead::BitFlag32& getFlags118() { return _118; }

private:
    // TODO: incomplete
    u8 _0[0x60];
    f32 mMoveSpeed;
    sead::Vector3f mFrontDir;
    sead::Vector3f mGravity;
    u8 _7c[0x110 - 0x7c];
    f32 mGravityFactor;
    u16 mFlags;
    sead::BitFlag8 mFlags2;
    sead::BitFlag32 _118;
    u8 _11c[0x210 - 0x11c];
    f32 mDepthInWater;
    u8 _214[0x224 - 0x214];
    s32 mFormIdxMaybe;
};

}  // namespace ksys::phys
