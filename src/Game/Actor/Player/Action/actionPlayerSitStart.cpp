#include "Game/Actor/Player/Action/actionPlayerSitStart.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

PlayerSitStart::PlayerSitStart(const InitArg& arg) : PlayerAction(arg) {}

void PlayerSitStart::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

void PlayerSitStart::leave_() {
    if (auto* controller = getPlayer()->getCharacterController())
        controller->setGravityFactor(1.0f);
}

void PlayerSitStart::calc_() {
    getPlayer()->applyAnimDrivenVelocityToCharController(sead::Vector3f::zero);
    if (getPlayer()->getASList()->isFinishedMaybe(0, 0))
        setFinished();
}

}  // namespace uking::action
