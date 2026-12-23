#include "Game/Actor/Player/Action/actionPlayerLadderUpEnd.h"

namespace uking::action {

PlayerLadderUpEnd::PlayerLadderUpEnd(const InitArg& arg) : PlayerAction(arg) {}

void PlayerLadderUpEnd::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    getPlayer()->_cf0.set(0x200000);
    getPlayer()->_cf0.set(0x200);
    getPlayer()->clearMoveSpeedAndVelocity();
    getPlayer()->switchToAnimSequenceMaybe("LadderUpEd", true, -1.0f);
    getPlayer()->_181c.y = getPlayer()->_2100 + act::cLadderStepHeightMaybe * -4.0f;
}

void PlayerLadderUpEnd::leave_() {}

void PlayerLadderUpEnd::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
