#include "Game/Actor/Action/actionOnLeaveAttackInterval.h"
#include "Game/Actor/actEnemy.h"

namespace uking::action {

OnLeaveAttackInterval::OnLeaveAttackInterval(const InitArg& arg) : ksys::act::ai::Action(arg) {}

OnLeaveAttackInterval::~OnLeaveAttackInterval() = default;

bool OnLeaveAttackInterval::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void OnLeaveAttackInterval::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.set(Flag::Changeable);
}

void OnLeaveAttackInterval::leave_() {
    if (auto* enemy = static_cast<act::Enemy*>(mActor))
        enemy->resetAttackTimer(1.0f);
}

void OnLeaveAttackInterval::loadParams_() {}

void OnLeaveAttackInterval::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
