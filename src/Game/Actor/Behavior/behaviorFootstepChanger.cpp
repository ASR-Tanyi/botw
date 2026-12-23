#include "Game/Actor/Behavior/behaviorFootstepChanger.h"

namespace uking::behavior {

FootstepChanger::FootstepChanger(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

FootstepChanger::~FootstepChanger() = default;

bool FootstepChanger::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void FootstepChanger::enter() {}

void FootstepChanger::calc() {}

// FIXME: implement
void FootstepChanger::leave() {}

void FootstepChanger::loadParams() {
    getStaticParam(&mChangeDuration_s, "ChangeDuration");
    getStaticParam(&mFootstepKey_s, "FootstepKey");
}

}  // namespace uking::behavior
