#include "Game/Actor/Behavior/behaviorAnimalCounterFlagOn.h"

namespace uking::behavior {

AnimalCounterFlagOn::AnimalCounterFlagOn(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

AnimalCounterFlagOn::~AnimalCounterFlagOn() = default;

bool AnimalCounterFlagOn::init_(sead::Heap* heap) {
    return true;
}

void AnimalCounterFlagOn::enter() {
    if (mAnimalEnableCounterFlag_a)
        *mAnimalEnableCounterFlag_a = true;
}

void AnimalCounterFlagOn::calc() {}

void AnimalCounterFlagOn::leave() {
    if (mAnimalEnableCounterFlag_a)
        *mAnimalEnableCounterFlag_a = false;
}

void AnimalCounterFlagOn::loadParams() {
    getAITreeVariable(&mAnimalEnableCounterFlag_a, "AnimalEnableCounterFlag");
}

}  // namespace uking::behavior
