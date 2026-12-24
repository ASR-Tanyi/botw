#include "Game/Actor/Player/Action/actionPlayerSitEnd.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

PlayerSitEnd::PlayerSitEnd(const InitArg& arg) : PlayerAction(arg) {}

void PlayerSitEnd::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    getPlayer()->switchToAnimSequenceMaybe("SitDownEd", true, -1.0f);
    if (auto* controller = getPlayer()->getCharacterController())
        controller->setGravityFactor(0.0f);
}

void PlayerSitEnd::leave_() {
    if (auto* controller = getPlayer()->getCharacterController())
        controller->setGravityFactor(1.0f);
}

void PlayerSitEnd::calc_() {
    getPlayer()->applyAnimDrivenVelocityToCharController(sead::Vector3f::zero);
    if (getPlayer()->getASList()->isFinishedMaybe(0, 0))
        setFinished();
}

}  // namespace uking::action
