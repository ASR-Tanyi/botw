#include "Game/Actor/Behavior/behaviorAnimalUnitIgnoreStickXLimit.h"

namespace uking::behavior {

AnimalUnitIgnoreStickXLimit::AnimalUnitIgnoreStickXLimit(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

AnimalUnitIgnoreStickXLimit::~AnimalUnitIgnoreStickXLimit() = default;

bool AnimalUnitIgnoreStickXLimit::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void AnimalUnitIgnoreStickXLimit::enter() {}

void AnimalUnitIgnoreStickXLimit::calc() {}

// FIXME: implement
void AnimalUnitIgnoreStickXLimit::leave() {}

void AnimalUnitIgnoreStickXLimit::loadParams() {}

}  // namespace uking::behavior
