#include "Game/Actor/Behavior/behaviorDisableSkipCalcCloth.h"

namespace uking::behavior {

DisableSkipCalcCloth::DisableSkipCalcCloth(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

DisableSkipCalcCloth::~DisableSkipCalcCloth() = default;

bool DisableSkipCalcCloth::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void DisableSkipCalcCloth::enter() {}

void DisableSkipCalcCloth::calc() {}

// FIXME: implement
void DisableSkipCalcCloth::leave() {}

void DisableSkipCalcCloth::loadParams() {}

}  // namespace uking::behavior
