#include "Game/Actor/Player/Action/actionPlayerWaterDivingJump.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

PlayerWaterDivingJump::PlayerWaterDivingJump(const InitArg& arg) : PlayerAction(arg) {}

void PlayerWaterDivingJump::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

void PlayerWaterDivingJump::leave_() {
    if (auto* controller = getPlayer()->getCharacterController())
        controller->setMaxImpulse(getPlayer()->_1800);
}

void PlayerWaterDivingJump::loadParams_() {
    getStaticParam(&mDiveSpeedF_s, "DiveSpeedF");
    getStaticParam(&mDiveHeight_s, "DiveHeight");
    getStaticParam(&mDiveSpeedDec_s, "DiveSpeedDec");
}

void PlayerWaterDivingJump::calc_() {
    PlayerAction::calc_();
}

bool PlayerWaterDivingJump::isFinished() const {
    return getPlayer()->isSurfingOnGround();
}

}  // namespace uking::action
