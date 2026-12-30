#pragma once

#include <Havok/Common/Base/hkBase.h>
#include <math/seadVector.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

class CharacterController;

// TODO: incomplete, this should derive from hkpCharacterRigidBodyListener
class CharacterRigidBodyListener : public hkReferencedObject {
public:
    // 0x0000007100f652f8
    void set50(const sead::Vector3f& value);

    CharacterController* mController;
    /// In radians.
    f32 mMaxSlopeAngle;
    sead::Vector3f _1c;
    sead::Vector3f _28;
    bool mHasWallPlane = false;
    sead::Vector3f mWallPlanePoint;
    sead::Vector3f mWallPlaneNormal;
    sead::Vector3f _50;
};
KSYS_CHECK_SIZE_NX150(CharacterRigidBodyListener, 0x60);

}  // namespace ksys::phys
