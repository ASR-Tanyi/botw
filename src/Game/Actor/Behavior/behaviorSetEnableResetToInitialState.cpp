#include "Game/Actor/Behavior/behaviorSetEnableResetToInitialState.h"

namespace uking::behavior {

SetEnableResetToInitialState::SetEnableResetToInitialState(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

SetEnableResetToInitialState::~SetEnableResetToInitialState() = default;

bool SetEnableResetToInitialState::init_(sead::Heap* heap) {
    return true;
}

void SetEnableResetToInitialState::enter() {
    _30.reset(30.0f);
}

// FIXME: implement
void SetEnableResetToInitialState::calc() {}

void SetEnableResetToInitialState::leave() {}

void SetEnableResetToInitialState::loadParams() {}

}  // namespace uking::behavior
