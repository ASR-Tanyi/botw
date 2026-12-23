#include "Game/Actor/Player/Action/actionPlayerGrabStand.h"

namespace uking::action {

PlayerGrabStand::PlayerGrabStand(const InitArg& arg) : PlayerAction(arg) {}

void PlayerGrabStand::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    getPlayer()->_cec.set(1);
    getPlayer()->switchToAnimSequenceMaybe("GrabStand", true, -1.0f);
}

void PlayerGrabStand::leave_() {}

void PlayerGrabStand::calc_() {
    getPlayer()->stopMoving();
    getPlayer()->actionCommon();
    checkASFinishedOrHoldEvent();
}

}  // namespace uking::action
