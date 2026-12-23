#include "Game/Actor/Player/Action/actionPlayerHoldUpDRC.h"

namespace uking::action {

PlayerHoldUpDRC::PlayerHoldUpDRC(const InitArg& arg) : PlayerAction(arg) {}

void PlayerHoldUpDRC::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    getPlayer()->_cec.set(1);
    getPlayer()->_cf8.set(2);
    if (getPlayer()->isRidingHorse())
        getPlayer()->playUpperBodyAS(mASName_d.cstr(), false, -1.0f);
    else
        getPlayer()->switchToAnimSequenceMaybe(mASName_d.cstr(), true, -1.0f);
    getPlayer()->_1800 = 0;
}

void PlayerHoldUpDRC::leave_() {}

void PlayerHoldUpDRC::loadParams_() {
    getDynamicParam(&mIsContinued_d, "IsContinued");
    getDynamicParam(&mASName_d, "ASName");
}

void PlayerHoldUpDRC::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
