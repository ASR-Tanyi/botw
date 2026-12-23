#include "Game/Actor/Player/Action/actionPlayerLadderMove.h"

namespace uking::action {

PlayerLadderMove::PlayerLadderMove(const InitArg& arg) : PlayerAction(arg) {}

void PlayerLadderMove::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    getPlayer()->_cf0.set(0x200000);
    getPlayer()->_cec.set(0x10);
    getPlayer()->_cf0.set(0x200);
    getPlayer()->_181c = getPlayer()->_1810;
    if (getPlayer()->_d1c) {
        getPlayer()->_1810.y -= act::cLadderStepHeightMaybe;
        _28 = true;
        getPlayer()->switchToAnimSequenceMaybe("LadderDown", true, -1.0f);
    } else {
        getPlayer()->_1810.y += act::cLadderStepHeightMaybe;
        _28 = false;
        getPlayer()->switchToAnimSequenceMaybe("LadderUp", true, -1.0f);
    }
}

void PlayerLadderMove::leave_() {}

void PlayerLadderMove::loadParams_() {
    getStaticParam(&mDownMoveSpeed_s, "DownMoveSpeed");
}

void PlayerLadderMove::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
