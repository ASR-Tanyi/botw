#include "Game/Actor/Player/Action/actionPlayerStepMove.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

PlayerStepMove::PlayerStepMove(const InitArg& arg) : PlayerAction(arg) {}

void PlayerStepMove::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    getPlayer()->_cec.set(2);
    getPlayer()->_cec.set(0x8000000);
    getPlayer()->_cf0.set(4);
    getPlayer()->_cf4.set(0x200000);
    getPlayer()->_cf0.set(0x800);
    getPlayer()->_cf0.set(8);
    getPlayer()->switchToAnimSequenceMaybe("Stair", true, -1.0f);
    if (auto* controller = getPlayer()->getCharacterController()) {
        controller->sub_7100F5F458(ksys::phys::CharacterState::Climbing);
        controller->sub_7100F631E0(false);
    }
}

void PlayerStepMove::leave_() {
    if (auto* controller = getPlayer()->getCharacterController()) {
        controller->sub_7100F5F458(ksys::phys::CharacterState::Jumping);
        controller->sub_7100F631E0(true);
    }
}

void PlayerStepMove::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
