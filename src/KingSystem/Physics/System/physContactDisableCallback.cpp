#include "KingSystem/Physics/System/physContactDisableCallback.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace ksys::phys {

bool ContactDisableCallback::invoke(ContactPointInfo::ShouldDisableContact* disable,
                                    const ContactPointInfo::Event& event) {
    if (!event.body)
        return true;

    if (mFlags.isOn(2) && int(event.body->getGroundHitType()) == GroundHit::HitAll) {
        *disable = ContactPointInfo::ShouldDisableContact::Yes;
        return false;
    }

    if (mFlags.isOn(1) && event.body->getMotionType() == MotionType::Dynamic) {
        *disable = ContactPointInfo::ShouldDisableContact::Yes;
        return false;
    }

    return true;
}

}  // namespace ksys::phys
