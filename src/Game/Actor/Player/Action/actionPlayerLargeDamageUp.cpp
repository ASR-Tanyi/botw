#include "Game/Actor/Player/Action/actionPlayerLargeDamageUp.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

PlayerLargeDamageUp::PlayerLargeDamageUp(const InitArg& arg) : PlayerAction(arg) {}

void PlayerLargeDamageUp::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

void PlayerLargeDamageUp::leave_() {
    if (auto* controller = getPlayer()->getCharacterController())
        controller->changeFormMaybe(getPlayer()->_1cd4);
    getPlayer()->_c50.reset(0x40000000);
}

void PlayerLargeDamageUp::calc_() {
    getPlayer()->stopMoving();
    checkASFinishedOrHoldEvent();
    getPlayer()->actionCommon();
}

}  // namespace uking::action
