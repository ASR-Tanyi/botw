#pragma once

#include <Havok/Physics2012/Utilities/CharacterControl/CharacterRigidBody/hkpCharacterRigidBodyListener.h>
#include <math/seadVector.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

class CharacterController;

class CharacterRigidBodyListener : public hkpCharacterRigidBodyListener {
public:
    HK_DECLARE_CLASS_ALLOCATOR(CharacterRigidBodyListener)

    explicit CharacterRigidBodyListener(CharacterController* controller);
    ~CharacterRigidBodyListener() override;

    // 0x0000007100f63e8c
    void processActualPoints(hkpWorld* world, hkpCharacterRigidBody* character) override;
    // 0x0000007100f645ac
    void considerCollisionEntryForMassModification(hkpWorld* world,
                                                   hkpCharacterRigidBody* character) override;

    /// @param damping Negative if the direction should be reversed.
    void multiply50(f32 damping);
    void set50(const sead::Vector3f& value);
    void updateWallPlane();

    CharacterController* mController;
    /// In radians.
    f32 mMaxSlopeAngle = sead::Mathf::piHalf();
    sead::Vector3f _1c;
    sead::Vector3f _28;
    bool mHasWallPlane = false;
    sead::Vector3f mWallPlanePoint = sead::Vector3f::zero;
    sead::Vector3f mWallPlaneNormal = sead::Vector3f::zero;
    sead::Vector3f _50 = sead::Vector3f::zero;

private:
    // 0x0000007100f653b0
    void addWallPlane(const sead::Vector3f& point, const sead::Vector3f& normal);
};
KSYS_CHECK_SIZE_NX150(CharacterRigidBodyListener, 0x60);

}  // namespace ksys::phys
