#include "Game/Actor/Behavior/behaviorSetReceivedImpulseRate.h"

namespace uking::behavior {

SetReceivedImpulseRate::SetReceivedImpulseRate(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

// FIXME: implement
void SetReceivedImpulseRate::scaleImpulse(ImpulseInfoMaybe* info) {}

SetReceivedImpulseRate::~SetReceivedImpulseRate() = default;

// FIXME: implement
bool SetReceivedImpulseRate::init_(sead::Heap* heap) {
    return true;
}

void SetReceivedImpulseRate::enter() {}

void SetReceivedImpulseRate::calc() {}

void SetReceivedImpulseRate::leave() {}

void SetReceivedImpulseRate::loadParams() {
    getStaticParam(&mImpulseRate_s, "ImpulseRate");
}

}  // namespace uking::behavior
