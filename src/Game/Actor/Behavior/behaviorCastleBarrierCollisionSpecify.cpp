#include "Game/Actor/Behavior/behaviorCastleBarrierCollisionSpecify.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::behavior {

CastleBarrierCollisionSpecify::CastleBarrierCollisionSpecify(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

void CastleBarrierCollisionSpecify::setUpColBody(ksys::phys::RigidBody* body) {
    body->setGroundHitMask(body->getContactLayer(), 0);
}

bool CastleBarrierCollisionSpecify::init_(sead::Heap* heap) {
    mColBodySetup.bind(this, &CastleBarrierCollisionSpecify::setUpColBody);
    return true;
}

// FIXME: implement
void CastleBarrierCollisionSpecify::enter() {}

// FIXME: implement
void CastleBarrierCollisionSpecify::leave() {}

}  // namespace uking::behavior
