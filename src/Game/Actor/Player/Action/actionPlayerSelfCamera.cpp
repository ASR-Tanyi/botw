#include "Game/Actor/Player/Action/actionPlayerSelfCamera.h"

namespace uking::action {

PlayerSelfCamera::PlayerSelfCamera(const InitArg& arg) : PlayerAction(arg) {}

void PlayerSelfCamera::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    getPlayer()->_cf4.set(1);
    getPlayer()->_cec.set(1);
    getPlayer()->_cf0.set(4);
    getPlayer()->_cf0.set(0x80000);
    getPlayer()->stopMoving();
    getPlayer()->switchToAnimSequenceMaybe("Wait", true, -1.0f);
    getPlayer()->_17f0 = true;
    getPlayer()->_1834 = act::getCameraYawIdx() + sead::Mathf::cHalfRoundIdx;
}

void PlayerSelfCamera::leave_() {}

void PlayerSelfCamera::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
