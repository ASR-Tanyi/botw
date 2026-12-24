#include "Game/Actor/Behavior/behaviorChangeEnemyNoticeUIState.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

ChangeEnemyNoticeUIState::ChangeEnemyNoticeUIState(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

ChangeEnemyNoticeUIState::~ChangeEnemyNoticeUIState() = default;

bool ChangeEnemyNoticeUIState::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void ChangeEnemyNoticeUIState::enter() {
    s32 state = *mKey_s;
    if (state == 4)
        state = 5;
    mActor->m93(state, 0.0f);
}

void ChangeEnemyNoticeUIState::calc() {}

void ChangeEnemyNoticeUIState::leave() {}

void ChangeEnemyNoticeUIState::loadParams() {
    getStaticParam(&mKey_s, "Key");
}

}  // namespace uking::behavior
