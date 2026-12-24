#include "Game/Actor/Player/Action/actionPlayerWallSlip.h"
#include "KingSystem/ActorSystem/AS/ASList.h"

namespace uking::action {

PlayerWallSlip::PlayerWallSlip(const InitArg& arg) : PlayerAction(arg) {}

void PlayerWallSlip::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

void PlayerWallSlip::leave_() {}

void PlayerWallSlip::loadParams_() {
    getStaticParam(&mJumpHeight_s, "JumpHeight");
}

void PlayerWallSlip::calc_() {
    PlayerAction::calc_();
}

bool PlayerWallSlip::isFinished() const {
    if (getPlayer()->isSurfingOnGround())
        return true;
    return getPlayer()->getASList()->isFinishedMaybe(0, 0);
}

}  // namespace uking::action
