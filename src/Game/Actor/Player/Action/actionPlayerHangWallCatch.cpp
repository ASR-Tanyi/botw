#include "Game/Actor/Player/Action/actionPlayerHangWallCatch.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

PlayerHangWallCatch::PlayerHangWallCatch(const InitArg& arg) : PlayerAction(arg) {}

void PlayerHangWallCatch::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

void PlayerHangWallCatch::leave_() {
    if (auto* controller = getPlayer()->getCharacterController())
        controller->sub_7100F5F458(ksys::phys::CharacterState::Jumping);
}

void PlayerHangWallCatch::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
