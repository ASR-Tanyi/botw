#include "Game/Actor/Player/Action/actionPlayerDeadWait.h"

namespace uking::action {

PlayerDeadWait::PlayerDeadWait(const InitArg& arg) : PlayerAction(arg) {}

void PlayerDeadWait::enter_(ksys::act::ai::InlineParamPack* params) {
    const bool is_climbing = getPlayer()->isClimbing();
    const bool cf4_2 = getPlayer()->_cf4.isOn(2);
    const bool is_swimming = getPlayer()->isSwimming();
    PlayerAction::enter_(params);
    getPlayer()->_cec.set(0x80000000);
    getPlayer()->_cf0.set(0x100);
    if (is_climbing)
        getPlayer()->_cec.set(0x80);
    if (cf4_2)
        getPlayer()->_cf4.set(2);
    if (is_swimming)
        getPlayer()->_cec.set(0x400);
}

void PlayerDeadWait::leave_() {}

void PlayerDeadWait::calc_() {
    event::callPlayerGameOverDemo(getPlayer());
}

}  // namespace uking::action
