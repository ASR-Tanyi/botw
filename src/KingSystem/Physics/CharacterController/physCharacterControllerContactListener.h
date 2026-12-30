#pragma once

#include <Havok/Physics2012/Dynamics/Collide/ContactListener/hkpContactListener.h>
#include <math/seadVector.h>
#include "KingSystem/Physics/physMaterialMask.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

class CharacterController;
class RigidBody;

class CharacterControllerContactListener : public hkpContactListener {
public:
    explicit CharacterControllerContactListener(CharacterController* controller);
    ~CharacterControllerContactListener() override;

    // 0x0000007100f65b60
    void contactPointCallback(const hkpContactPointEvent& event) override;
    void collisionAddedCallback(const hkpCollisionEvent& event) override;
    void collisionRemovedCallback(const hkpCollisionEvent& event) override;

    void setDir(const sead::Vector3f& dir);
    void set6a(bool on);
    bool get6b() const;
    const sead::Vector3f& get74() const;

    CharacterController* mController;
    u32 _10 = 0;
    u32 _14 = 0;
    MaterialMask mMaterialMask1{0u};
    MaterialMask mMaterialMask2{0u};
    sead::Vector3f _48 = sead::Vector3f::zero;
    sead::Vector3f _54 = sead::Vector3f::zero;
    f32 _60 = 0.0;
    u32 _64 = 0x1f;
    bool _68 = false;
    bool _69 = false;
    bool _6a = false;
    bool _6b = false;
    bool _6c = false;
    bool _6d = false;
    bool _6e = false;
    bool _6f = false;
    bool _70 = false;
    sead::Vector3f _74 = sead::Vector3f::zero;
    sead::Vector3f mUpDir = sead::Vector3f::ey;
    /// Perpendicular to the direction and to the up vector.
    sead::Vector3f mSideDir = sead::Vector3f::ez;
    sead::Vector3f _98 = sead::Vector3f::zero;

private:
    /// Makes sure that bodies which are pushed by the character do not push it back.
    void updateMassScaling(const hkpContactPointEvent& event, RigidBody* body);
    /// @return whether the contact has been disabled.
    bool disableEdgeContact(const hkpContactPointEvent& event, const sead::Vector3f& pos,
                            const sead::Vector3f& normal);
    void sub_7100F66628(const sead::Vector3f& pos, const sead::Vector3f& normal);
};
KSYS_CHECK_SIZE_NX150(CharacterControllerContactListener, 0xa8);

}  // namespace ksys::phys
