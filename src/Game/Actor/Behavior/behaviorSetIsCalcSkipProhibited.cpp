#include "Game/Actor/Behavior/behaviorSetIsCalcSkipProhibited.h"

namespace uking::behavior {

SetIsCalcSkipProhibited::SetIsCalcSkipProhibited(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

SetIsCalcSkipProhibited::~SetIsCalcSkipProhibited() = default;

bool SetIsCalcSkipProhibited::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void SetIsCalcSkipProhibited::enter() {}

void SetIsCalcSkipProhibited::calc() {}

// FIXME: implement
void SetIsCalcSkipProhibited::leave() {}

void SetIsCalcSkipProhibited::loadParams() {}

}  // namespace uking::behavior
