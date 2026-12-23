#include "Game/Actor/Player/Action/actionPlayerBowFall.h"

namespace uking::action {

PlayerBowFall::PlayerBowFall(const InitArg& arg) : PlayerFall(arg) {}

void PlayerBowFall::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerFall::enter_(params);
    getPlayer()->_cec.set(0x20000000);
    getPlayer()->_cf0.set(4);
}

void PlayerBowFall::leave_() {}

void PlayerBowFall::loadParams_() {
    PlayerFall::loadParams_();
}

void PlayerBowFall::calc_() {
    PlayerFall::calc_();
}

}  // namespace uking::action
