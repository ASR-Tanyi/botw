#include "Game/Actor/Behavior/behaviorOnLeaveResetAttackInterval.h"
#include "Game/Actor/actEnemy.h"

namespace uking::behavior {

OnLeaveResetAttackInterval::OnLeaveResetAttackInterval(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

OnLeaveResetAttackInterval::~OnLeaveResetAttackInterval() = default;

bool OnLeaveResetAttackInterval::init_(sead::Heap* heap) {
    return true;
}

void OnLeaveResetAttackInterval::enter() {}

void OnLeaveResetAttackInterval::calc() {}

// FIXME: implement
void OnLeaveResetAttackInterval::leave() {
    if (auto* enemy = static_cast<uking::act::Enemy*>(mActor))
        enemy->resetAttackTimer(1.0f);
}

void OnLeaveResetAttackInterval::loadParams() {}

}  // namespace uking::behavior
