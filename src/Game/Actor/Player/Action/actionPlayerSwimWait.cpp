#include "Game/Actor/Player/Action/actionPlayerSwimWait.h"

namespace uking::action {

PlayerSwimWait::PlayerSwimWait(const InitArg& arg) : PlayerAction(arg) {}

void PlayerSwimWait::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

void PlayerSwimWait::leave_() {}

void PlayerSwimWait::loadParams_() {
    getStaticParam(&mEnergyWait_s, "EnergyWait");
    getStaticParam(&mDecSpeedRate_s, "DecSpeedRate");
}

void PlayerSwimWait::calc_() {
    PlayerAction::calc_();
}

bool PlayerSwimWait::isFinished() const {
    return getPlayer()->_209c > 0.05f;
}

}  // namespace uking::action
