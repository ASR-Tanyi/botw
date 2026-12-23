#include "Game/Actor/Player/Action/actionPlayerBackJumpLand.h"

namespace uking::action {

PlayerBackJumpLand::PlayerBackJumpLand(const InitArg& arg) : PlayerAction(arg) {}

void PlayerBackJumpLand::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

void PlayerBackJumpLand::leave_() {
    getPlayer()->_1d70.reset(0);
}

void PlayerBackJumpLand::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
