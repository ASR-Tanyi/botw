#pragma once
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include "KingSystem/Physics/physDefines.h"

namespace ksys::phys {

class UserTag;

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
    // 0x0000007100f5fc8c
    void setRotationMaybe(const sead::Matrix34f& mtx);
    void sub_7100F62B70(f32 value);
    f32 sub_7100F62B78() const;
    /// @return false if there is no ground.
    bool sub_7100F5F234(sead::Vector3f* normal);
    void sub_7100F5F458(int state);
    void sub_7100F5F6FC(const sead::Vector3f& velocity);
    void sub_7100F5F938(const sead::Matrix34f& mtx);
    void sub_7100F5FB24(const sead::Vector3f& velocity);
    void sub_7100F5FBE0(const sead::Vector3f& pos);
    void sub_7100F60398(const sead::Vector3f& impulse);
    void sub_7100F60464(const sead::Vector3f& pos);
    void sub_7100F60500(const sead::Matrix34f& mtx);
    void sub_7100F605F0();
    void sub_7100F60604();
    void sub_7100F60AE0();
    void enableContactLayer(ContactLayer);
    void disableContactLayer(ContactLayer);
    // 0x0000007100f62d3c
    void setEntityMotionFlag8(bool set);
    // 0x0000007100f5eda8
    UserTag* getUserTag() const;

    const sead::Vector3f& getGravity() const { return mGravity; }
    f32 getGravityFactor() const { return mGravityFactor; }
    // 0x0000007100f5eeb8
    void setGravityFactor(f32 factor);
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
    sead::BitFlag32 _118;
};

}  // namespace ksys::phys
