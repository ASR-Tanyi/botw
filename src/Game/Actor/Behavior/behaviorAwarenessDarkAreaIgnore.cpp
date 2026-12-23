#include "Game/Actor/Behavior/behaviorAwarenessDarkAreaIgnore.h"

namespace uking::behavior {

AwarenessDarkAreaIgnore::AwarenessDarkAreaIgnore(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

AwarenessDarkAreaIgnore::~AwarenessDarkAreaIgnore() = default;

bool AwarenessDarkAreaIgnore::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void AwarenessDarkAreaIgnore::enter() {}

void AwarenessDarkAreaIgnore::calc() {}

// FIXME: implement
void AwarenessDarkAreaIgnore::leave() {}

void AwarenessDarkAreaIgnore::loadParams() {}

}  // namespace uking::behavior
