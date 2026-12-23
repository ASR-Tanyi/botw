#include "Game/Actor/Player/Action/actionPlayerGuardBreak.h"

namespace uking::action {

PlayerGuardBreak::PlayerGuardBreak(const InitArg& arg) : PlayerAction(arg) {}

void PlayerGuardBreak::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    getPlayer()->_cf0.set(0x80);
    getPlayer()->_cf4.set(0x4000000);
    if (!getPlayer()->isSurfingOnGround())
        getPlayer()->_cec.set(2);
    if (!getPlayer()->_c40.isOn(8) && getPlayer()->isShieldEquippedImpl())
        getPlayer()->drawShield();
    getPlayer()->stopUpperBodyASIfActive();
    getPlayer()->_1c68 = getPlayer()->getFacingYawIdx() + sead::Mathf::cHalfRoundIdx;
    getPlayer()->switchToAnimSequenceMaybe("GuardBreak", true, -1.0f);
}

void PlayerGuardBreak::leave_() {}

void PlayerGuardBreak::loadParams_() {}

void PlayerGuardBreak::calc_() {
    if (getPlayer()->isSurfingOnGround())
        getPlayer()->_cec.reset(2);
    getPlayer()->applyAnimDrivenVelocityToMove();
    checkASFinishedOrHoldEvent();
    getPlayer()->actionCommon();
}

}  // namespace uking::action
