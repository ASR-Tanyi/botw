#include "Game/Actor/Player/Action/actionPlayerFrontRoll.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

PlayerFrontRoll::PlayerFrontRoll(const InitArg& arg) : PlayerAction(arg) {}

void PlayerFrontRoll::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

void PlayerFrontRoll::leave_() {
    getPlayer()->_14c0 = false;
    if (auto* controller = getPlayer()->getCharacterController())
        controller->changeFormMaybe(getPlayer()->_1cd4);
}

void PlayerFrontRoll::loadParams_() {
    getStaticParam(&mEnergyDec_s, "EnergyDec");
    getStaticParam(&mSpeedDecByAngle_s, "SpeedDecByAngle");
}

void PlayerFrontRoll::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
