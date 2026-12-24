#include "Game/Actor/Player/Action/actionPlayerSuperJumpCharge.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

PlayerSuperJumpCharge::PlayerSuperJumpCharge(const InitArg& arg) : PlayerAction(arg) {}

void PlayerSuperJumpCharge::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

void PlayerSuperJumpCharge::leave_() {
    getPlayer()->_1cbe = false;
    if (auto* controller = getPlayer()->getCharacterController())
        controller->changeFormMaybe(getPlayer()->_1cd4);
}

void PlayerSuperJumpCharge::loadParams_() {
    getStaticParam(&mChargeTime_s, "ChargeTime");
}

void PlayerSuperJumpCharge::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
