#include "Game/Actor/Behavior/behaviorSetCollisionImpulseScale.h"

namespace uking::behavior {

SetCollisionImpulseScale::SetCollisionImpulseScale(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

SetCollisionImpulseScale::~SetCollisionImpulseScale() = default;

bool SetCollisionImpulseScale::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void SetCollisionImpulseScale::enter() {}

void SetCollisionImpulseScale::calc() {}

// FIXME: implement
void SetCollisionImpulseScale::leave() {}

void SetCollisionImpulseScale::loadParams() {
    getStaticParam(&mScale_s, "Scale");
}

}  // namespace uking::behavior
