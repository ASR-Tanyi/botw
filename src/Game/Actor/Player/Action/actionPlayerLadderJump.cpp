#include "Game/Actor/Player/Action/actionPlayerLadderJump.h"

namespace uking::action {

PlayerLadderJump::PlayerLadderJump(const InitArg& arg) : PlayerAction(arg) {}

void PlayerLadderJump::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

void PlayerLadderJump::leave_() {
    getPlayer()->_181c = getPlayer()->_1810;
}

void PlayerLadderJump::loadParams_() {
    getStaticParam(&mEnergyJump_s, "EnergyJump");
}

void PlayerLadderJump::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
