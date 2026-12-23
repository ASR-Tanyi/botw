#include "Game/Actor/Player/Action/actionPlayerDestinationMove.h"

namespace uking::action {

PlayerDestinationMove::PlayerDestinationMove(const InitArg& arg) : PlayerGuidedMove(arg) {}

void PlayerDestinationMove::enter_(ksys::act::ai::InlineParamPack* params) {
    const sead::Vector3f dest_pos{*mDestPosX_d, *mDestPosY_d, *mDestPosZ_d};
    mOffset = dest_pos - getPlayer()->mPos;
    PlayerGuidedMove::enter_(params);
}

bool PlayerDestinationMove::getTargetPos(sead::Vector3f* pos) const {
    pos->set(*mDestPosX_d, *mDestPosY_d, *mDestPosZ_d);
    return true;
}

void PlayerDestinationMove::leave_() {
    PlayerGuidedMove::leave_();
}

void PlayerDestinationMove::loadParams_() {
    PlayerGuidedMove::loadParams_();
    getDynamicParam(&mDestPosX_d, "DestPosX");
    getDynamicParam(&mDestPosY_d, "DestPosY");
    getDynamicParam(&mDestPosZ_d, "DestPosZ");
}

void PlayerDestinationMove::calc_() {
    PlayerGuidedMove::calc_();
}

}  // namespace uking::action
