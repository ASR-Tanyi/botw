#include "Game/Actor/Player/Action/actionPlayerSwimLand.h"

namespace uking::action {

PlayerSwimLand::PlayerSwimLand(const InitArg& arg) : PlayerAction(arg) {}

void PlayerSwimLand::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    getPlayer()->_cec.set(0x400);
    getPlayer()->switchToAnimSequenceMaybe("SwimWait", true, -1.0f);
    getPlayer()->setMoveSpeed(0.3f);
    getPlayer()->_1844.reset(15.0f);
}

void PlayerSwimLand::leave_() {}

void PlayerSwimLand::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
