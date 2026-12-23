#include "Game/Actor/Player/Action/actionPlayerHorseGetOff.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

PlayerHorseGetOff::PlayerHorseGetOff(const InitArg& arg) : PlayerAction(arg) {}

void PlayerHorseGetOff::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    getPlayer()->_cec.set(2);
    getPlayer()->_cec.set(0x200000);
    getPlayer()->_c44.set(2);
    getPlayer()->stopUpperBodyAS(true);
    getPlayer()->switchToAnimSequenceMaybe("DismountHorse", true, -1.0f);
    if (auto* controller = getPlayer()->getCharacterController())
        controller->sub_7100F5F458(ksys::phys::CharacterState::Climbing);
    _28 = 0;
    getPlayer()->_17f1 = true;
    getPlayer()->_1844.reset(30.0f);
}

void PlayerHorseGetOff::leave_() {
    if (auto* controller = getPlayer()->getCharacterController())
        controller->sub_7100F5F458(ksys::phys::CharacterState::Jumping);
}

void PlayerHorseGetOff::loadParams_() {
    getStaticParam(&mSideFallSpeed_s, "SideFallSpeed");
}

void PlayerHorseGetOff::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
