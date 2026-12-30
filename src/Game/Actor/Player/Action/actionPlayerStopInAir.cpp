#include "Game/Actor/Player/Action/actionPlayerStopInAir.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

PlayerStopInAir::PlayerStopInAir(const InitArg& arg) : PlayerAction(arg) {}

void PlayerStopInAir::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

void PlayerStopInAir::leave_() {
    PlayerAction::leave_();
}

void PlayerStopInAir::loadParams_() {
    getDynamicParam(&mNoFixed_d, "NoFixed");
}

void PlayerStopInAir::calc_() {
    if (auto* controller = getPlayer()->getCharacterController())
        controller->setLinearVelocity(sead::Vector3f::zero);
    if (getPlayer()->_c98.isOn(0x800000))
        getPlayer()->_1810 = sead::Vector3f::zero;
    setFinished();
}

}  // namespace uking::action
