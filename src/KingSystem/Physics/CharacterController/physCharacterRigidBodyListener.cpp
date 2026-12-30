#include "KingSystem/Physics/CharacterController/physCharacterRigidBodyListener.h"
#include <cmath>
#include "KingSystem/System/VFR.h"

namespace ksys::phys {

CharacterRigidBodyListener::CharacterRigidBodyListener(CharacterController* controller)
    : mController(controller) {}

CharacterRigidBodyListener::~CharacterRigidBodyListener() = default;

void CharacterRigidBodyListener::multiply50(f32 damping) {
    f32 scale;
    if (damping >= 0)
        scale = std::pow(damping, VFR::instance()->getDeltaFrame());
    else
        scale = -std::pow(-damping, VFR::instance()->getDeltaFrame());
    _50 *= scale;
}

void CharacterRigidBodyListener::set50(const sead::Vector3f& value) {
    if (value.squaredLength() > 400.0f) {
        sead::Vector3f dir = value;
        dir.normalize();
        _50 = dir * 20.0f;
    } else {
        _50 = value;
    }
}

void CharacterRigidBodyListener::updateWallPlane() {
    if (mHasWallPlane)
        addWallPlane(mWallPlanePoint, mWallPlaneNormal);
}

}  // namespace ksys::phys
