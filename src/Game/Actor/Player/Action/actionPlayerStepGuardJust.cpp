#include "Game/Actor/Player/Action/actionPlayerStepGuardJust.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

PlayerStepGuardJust::PlayerStepGuardJust(const InitArg& arg) : PlayerAction(arg) {}

void PlayerStepGuardJust::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    getPlayer()->_cec.set(2);
    getPlayer()->playUpperBodyAS("GuardJust", false, -1.0f);
    if (auto* controller = getPlayer()->getCharacterController()) {
        controller->sub_7100F5EF08(true);
        controller->sub_7100F62B70(*mJumpHeight_s * getPlayer()->getStatusEffectSpeedImpl());
    }
}

void PlayerStepGuardJust::leave_() {}

void PlayerStepGuardJust::loadParams_() {
    getStaticParam(&mJumpHeight_s, "JumpHeight");
}

void PlayerStepGuardJust::calc_() {
    if (getPlayer()->_d10)
        getPlayer()->turnToAttentionTarget();
    getPlayer()->actionCommon();
}

bool PlayerStepGuardJust::isFinished() const {
    return getPlayer()->isSurfingOnGround();
}

}  // namespace uking::action
