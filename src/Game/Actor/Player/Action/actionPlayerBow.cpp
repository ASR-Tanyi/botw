#include "Game/Actor/Player/Action/actionPlayerBow.h"

namespace uking::action {

PlayerBow::PlayerBow(const InitArg& arg) : PlayerAction(arg) {}

void PlayerBow::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    getPlayer()->_cec.set(0x20000000);
    getPlayer()->_cec.set(0x10000000);
    getPlayer()->_cec.set(0x8000000);
    getPlayer()->_cf0.set(4);
    getPlayer()->_cf4.set(0x400000);
    getPlayer()->_1844.reset(0);
    getPlayer()->_17f0 = false;
}

void PlayerBow::leave_() {}

void PlayerBow::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
