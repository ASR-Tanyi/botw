#include "Game/Actor/Player/Action/actionPlayerRemainsBlow.h"

namespace uking::action {

PlayerRemainsBlow::PlayerRemainsBlow(const InitArg& arg) : PlayerAction(arg) {}

void PlayerRemainsBlow::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

void PlayerRemainsBlow::leave_() {}

void PlayerRemainsBlow::loadParams_() {
    getStaticParam(&mInitSpeed_s, "InitSpeed");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
}

void PlayerRemainsBlow::calc_() {
    if (getPlayer()->isSurfingOnGround())
        setFinished();
    getPlayer()->actionCommon();
}

}  // namespace uking::action
