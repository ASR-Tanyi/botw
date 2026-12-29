#pragma once

#include <container/seadBuffer.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Chemical/chmBody.h"

namespace ksys::chm {

/// The chemical objects of an actor.
// TODO: incomplete
class ObjectSet {
public:
    virtual ~ObjectSet();

    s32 getNumObjects() const { return mBodies.size() + mNumExtraObjects; }
    s32 getNumExtraObjects() const { return mNumExtraObjects; }
    s32 get68() const { return _68; }

    Body* getBody(s32 idx);
    act::Chemical* getObject(s32 idx);
    /// Fades all effects.
    void stopEffects();
    // 0x0000007100e37788
    act::Chemical* sub_7100E37788(s32 idx);
    act::Chemical* sub_7100E380FC(s32 idx);
    // 0x0000007100e381dc
    act::Chemical* sub_7100E381DC(const sead::SafeString& name);
    act::Chemical* sub_7100E3816C(s32 idx);
    // 0x0000007100e382c4
    s32 sub_7100E382C4(phys::RigidBody* body);
    /// Checks the state of every object that has rigid attribute 4.
    // TODO: figure out what the attribute is.
    bool isBurntOutMaybe();
    void sub_7100E39614(bool on);
    void setFlag400(bool on);

private:
    /* 0x08 */ sead::CriticalSection mCS;
    u8 _48[0x58 - 0x48];
    /* 0x58 */ sead::Buffer<Body> mBodies;
    /* 0x68 */ s32 _68;
    /* 0x70 */ sead::Buffer<Body> mExtraBodies;
    /* 0x80 */ u32 mNumExtraObjects;
};

}  // namespace ksys::chm
