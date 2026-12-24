#include "Game/Actor/Player/Action/actionPlayerSquatDamage.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

PlayerSquatDamage::PlayerSquatDamage(const InitArg& arg) : PlayerAction(arg) {}

void PlayerSquatDamage::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    getPlayer()->_cec.set(4);
    getPlayer()->_cec.set(0x80000000);
    getPlayer()->switchToAnimSequenceMaybe("SquatDamage", true, -1.0f);
    getPlayer()->stopMoving();
    if (auto* controller = getPlayer()->getCharacterController())
        controller->changeFormMaybe(getPlayer()->_1cd8);
    getPlayer()->getAwarenessSourceHolder()->getSource()->setFlag(0, true);
}

void PlayerSquatDamage::leave_() {
    if (auto* controller = getPlayer()->getCharacterController())
        controller->changeFormMaybe(getPlayer()->_1cd4);
    getPlayer()->getAwarenessSourceHolder()->getSource()->setFlag(0, false);
}

void PlayerSquatDamage::calc_() {
    getPlayer()->applyAnimDrivenVelocityToMove();
    checkASFinishedOrHoldEvent();
    getPlayer()->actionCommon();
}

}  // namespace uking::action
