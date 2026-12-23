#include "Game/Actor/Behavior/behaviorSetEnableResetToInitialState.h"

namespace uking::behavior {

SetEnableResetToInitialState::SetEnableResetToInitialState(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

SetEnableResetToInitialState::~SetEnableResetToInitialState() = default;

bool SetEnableResetToInitialState::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void SetEnableResetToInitialState::enter() {}

// FIXME: implement
void SetEnableResetToInitialState::calc() {}

void SetEnableResetToInitialState::leave() {}

void SetEnableResetToInitialState::loadParams() {}

}  // namespace uking::behavior
