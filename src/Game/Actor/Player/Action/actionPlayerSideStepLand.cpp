#include "Game/Actor/Player/Action/actionPlayerSideStepLand.h"

namespace uking::action {

PlayerSideStepLand::PlayerSideStepLand(const InitArg& arg) : PlayerAction(arg) {}

void PlayerSideStepLand::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

void PlayerSideStepLand::leave_() {
    getPlayer()->_1d70.reset(0);
}

void PlayerSideStepLand::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
