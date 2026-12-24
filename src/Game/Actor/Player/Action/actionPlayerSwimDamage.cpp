#include "Game/Actor/Player/Action/actionPlayerSwimDamage.h"

namespace uking::action {

PlayerSwimDamage::PlayerSwimDamage(const InitArg& arg) : PlayerAction(arg) {}

void PlayerSwimDamage::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    getPlayer()->_cec.set(0x400);
    getPlayer()->_cec.set(0x80000000);
    getPlayer()->_cf4.set(0x80);
    getPlayer()->switchToAnimSequenceMaybe("DamageS", true, -1.0f);
}

void PlayerSwimDamage::leave_() {}

void PlayerSwimDamage::calc_() {
    getPlayer()->applyAnimDrivenVelocityToMove();
    checkASFinishedOrHoldEvent();
    getPlayer()->actionCommon();
}

}  // namespace uking::action
