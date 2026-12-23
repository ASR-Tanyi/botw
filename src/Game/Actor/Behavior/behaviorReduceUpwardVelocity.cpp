#include "Game/Actor/Behavior/behaviorReduceUpwardVelocity.h"

namespace uking::behavior {

ReduceUpwardVelocity::ReduceUpwardVelocity(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

ReduceUpwardVelocity::~ReduceUpwardVelocity() = default;

bool ReduceUpwardVelocity::init_(sead::Heap* heap) {
    return true;
}

void ReduceUpwardVelocity::enter() {}

// FIXME: implement
void ReduceUpwardVelocity::calc() {}

void ReduceUpwardVelocity::leave() {}

void ReduceUpwardVelocity::loadParams() {
    getStaticParam(&mImpulseScale_s, "ImpulseScale");
    getStaticParam(&mMinDownImpulse_s, "MinDownImpulse");
}

}  // namespace uking::behavior
