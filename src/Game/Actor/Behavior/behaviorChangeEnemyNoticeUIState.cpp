#include "Game/Actor/Behavior/behaviorChangeEnemyNoticeUIState.h"

namespace uking::behavior {

ChangeEnemyNoticeUIState::ChangeEnemyNoticeUIState(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

ChangeEnemyNoticeUIState::~ChangeEnemyNoticeUIState() = default;

bool ChangeEnemyNoticeUIState::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void ChangeEnemyNoticeUIState::enter() {}

void ChangeEnemyNoticeUIState::calc() {}

void ChangeEnemyNoticeUIState::leave() {}

void ChangeEnemyNoticeUIState::loadParams() {
    getStaticParam(&mKey_s, "Key");
}

}  // namespace uking::behavior
