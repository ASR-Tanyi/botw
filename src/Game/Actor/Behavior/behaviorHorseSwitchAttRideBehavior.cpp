#include "Game/Actor/Behavior/behaviorHorseSwitchAttRideBehavior.h"

namespace uking::behavior {

HorseSwitchAttRideBehavior::HorseSwitchAttRideBehavior(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

HorseSwitchAttRideBehavior::~HorseSwitchAttRideBehavior() = default;

bool HorseSwitchAttRideBehavior::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void HorseSwitchAttRideBehavior::enter() {}

void HorseSwitchAttRideBehavior::calc() {}

// FIXME: implement
void HorseSwitchAttRideBehavior::leave() {}

void HorseSwitchAttRideBehavior::loadParams() {}

}  // namespace uking::behavior
