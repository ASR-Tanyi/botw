#include "Game/Actor/Player/Action/actionPlayerGuardJustFall.h"

namespace uking::action {

PlayerGuardJustFall::PlayerGuardJustFall(const InitArg& arg) : PlayerAction(arg) {}

void PlayerGuardJustFall::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    getPlayer()->_cec.set(2);
    getPlayer()->switchToAnimSequenceMaybe("GuardJust", true, -1.0f);
}

void PlayerGuardJustFall::leave_() {}

void PlayerGuardJustFall::calc_() {
    checkASFinishedOrHoldEvent();
    if (getPlayer()->isSurfingOnGround())
        setFinished();
}

}  // namespace uking::action
