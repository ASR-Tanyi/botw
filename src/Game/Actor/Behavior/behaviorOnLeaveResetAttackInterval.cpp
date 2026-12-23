#include "Game/Actor/Behavior/behaviorOnLeaveResetAttackInterval.h"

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
void OnLeaveResetAttackInterval::leave() {}

void OnLeaveResetAttackInterval::loadParams() {}

}  // namespace uking::behavior
