#include "Game/Actor/Behavior/behaviorHorseSetCollarBehavior.h"

namespace uking::behavior {

HorseSetCollarBehavior::HorseSetCollarBehavior(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

HorseSetCollarBehavior::~HorseSetCollarBehavior() = default;

bool HorseSetCollarBehavior::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void HorseSetCollarBehavior::enter() {}

void HorseSetCollarBehavior::calc() {}

void HorseSetCollarBehavior::leave() {}

void HorseSetCollarBehavior::loadParams() {
    getStaticParam(&mHorseShoeFrame_s, "HorseShoeFrame");
}

}  // namespace uking::behavior
