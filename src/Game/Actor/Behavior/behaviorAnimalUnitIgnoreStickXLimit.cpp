#include "Game/Actor/Behavior/behaviorAnimalUnitIgnoreStickXLimit.h"
#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

AnimalUnitIgnoreStickXLimit::AnimalUnitIgnoreStickXLimit(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

AnimalUnitIgnoreStickXLimit::~AnimalUnitIgnoreStickXLimit() = default;

bool AnimalUnitIgnoreStickXLimit::init_(sead::Heap* heap) {
    return true;
}

void AnimalUnitIgnoreStickXLimit::enter() {
    if (auto* rideable = mActor->getRideableUnchecked())
        rideable->setIgnoreStickXLimitMaybe();
}

void AnimalUnitIgnoreStickXLimit::calc() {}

void AnimalUnitIgnoreStickXLimit::leave() {
    if (auto* rideable = mActor->getRideableUnchecked())
        rideable->resetIgnoreStickXLimitMaybe();
}

void AnimalUnitIgnoreStickXLimit::loadParams() {}

}  // namespace uking::behavior
