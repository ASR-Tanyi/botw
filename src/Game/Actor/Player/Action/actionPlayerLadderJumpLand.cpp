#include "Game/Actor/Player/Action/actionPlayerLadderJumpLand.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/physDefines.h"

namespace uking::action {

PlayerLadderJumpLand::PlayerLadderJumpLand(const InitArg& arg) : PlayerAction(arg) {}

void PlayerLadderJumpLand::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

void PlayerLadderJumpLand::leave_() {
    getPlayer()->_181c = getPlayer()->_1810;
    if (auto* controller = getPlayer()->getCharacterController()) {
        controller->disableContactLayer(ksys::phys::ContactLayer::EntityGround);
        controller->disableContactLayer(ksys::phys::ContactLayer::EntityGroundObject);
    }
}

void PlayerLadderJumpLand::loadParams_() {
    getDynamicParam(&mMoveDir_d, "MoveDir");
}

void PlayerLadderJumpLand::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
