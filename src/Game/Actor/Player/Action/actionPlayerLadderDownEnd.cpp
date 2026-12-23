#include "Game/Actor/Player/Action/actionPlayerLadderDownEnd.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

PlayerLadderDownEnd::PlayerLadderDownEnd(const InitArg& arg) : PlayerAction(arg) {}

void PlayerLadderDownEnd::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    getPlayer()->_cf0.set(0x200000);
    getPlayer()->_cec.set(0x10);
    getPlayer()->_cec.set(2);
    getPlayer()->_cf0.set(0x200);
    getPlayer()->clearMoveSpeedAndVelocity();
    getPlayer()->switchToAnimSequenceMaybe("LadderDownEd", true, -1.0f);
}

void PlayerLadderDownEnd::leave_() {
    if (auto* controller = getPlayer()->getCharacterController()) {
        controller->sub_7100F5F458(ksys::phys::CharacterState::Jumping);
        controller->sub_7100F5F6FC(sead::Vector3f::zero);
    }
}

void PlayerLadderDownEnd::calc_() {
    PlayerAction::calc_();
}

bool PlayerLadderDownEnd::isFinished() const {
    return getPlayer()->isSurfingOnGround();
}

}  // namespace uking::action
