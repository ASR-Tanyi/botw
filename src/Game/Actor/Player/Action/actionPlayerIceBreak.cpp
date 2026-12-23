#include "Game/Actor/Player/Action/actionPlayerIceBreak.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

PlayerIceBreak::PlayerIceBreak(const InitArg& arg) : PlayerAction(arg) {}

void PlayerIceBreak::enter_(ksys::act::ai::InlineParamPack* params) {
    const bool is_squatting = getPlayer()->isSquatting();
    PlayerAction::enter_(params);
    if (is_squatting)
        getPlayer()->_cec.set(4);
    if (getPlayer()->isSquatting()) {
        if (auto* controller = getPlayer()->getCharacterController())
            controller->changeFormMaybe(getPlayer()->_1cd8);
        getPlayer()->getAwarenessSourceHolder()->getSource()->setFlag(0, true);
    }
    getPlayer()->switchToAnimSequenceMaybe("FreezeBreak", true, -1.0f);
}

void PlayerIceBreak::leave_() {
    if (getPlayer()->isSquatting()) {
        getPlayer()->stopUpperBodyAS(true);
        if (auto* controller = getPlayer()->getCharacterController())
            controller->changeFormMaybe(getPlayer()->_1cd4);
        getPlayer()->getAwarenessSourceHolder()->getSource()->setFlag(0, false);
    }
}

void PlayerIceBreak::calc_() {
    getPlayer()->stopMoving();
    getPlayer()->actionCommon();
    checkASFinishedOrHoldEvent();
}

}  // namespace uking::action
