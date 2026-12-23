#include "Game/Actor/Player/Action/actionPlayerDestinationTurn.h"

namespace uking::action {

PlayerDestinationTurn::PlayerDestinationTurn(const InitArg& arg) : PlayerAction(arg) {}

void PlayerDestinationTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    getPlayer()->stopMoving();
    const f32 x = *mDestPosX_d;
    const f32 z = *mDestPosZ_d;
    const auto& pos = getPlayer()->mPos;
    mYaw = sead::Mathf::atan2Idx(x - pos.x, z - pos.z);
    if (getPlayer()->isRidingHorse())
        setFinished();
}

void PlayerDestinationTurn::leave_() {}

void PlayerDestinationTurn::loadParams_() {
    getDynamicParam(&mDestPosX_d, "DestPosX");
    getDynamicParam(&mDestPosY_d, "DestPosY");
    getDynamicParam(&mDestPosZ_d, "DestPosZ");
}

void PlayerDestinationTurn::calc_() {
    updateAnimation();
    if (getPlayer()->setYawMtx(mYaw, -1, -1, -1.0f) && isAnimFinished())
        setFinished();
    getPlayer()->stopMoving();
    getPlayer()->actionCommon();
}

}  // namespace uking::action
