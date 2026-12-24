#include "Game/Actor/Player/Action/actionPlayerSitWait.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

PlayerSitWait::PlayerSitWait(const InitArg& arg) : PlayerAction(arg) {}

void PlayerSitWait::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    getPlayer()->_cf0.set(0x20000000);
    getPlayer()->stopMoving();
    if (auto* controller = getPlayer()->getCharacterController())
        controller->setGravityFactor(0.0f);
    getPlayer()->_2098 = *mAutoRecoverRate_s;
}

void PlayerSitWait::leave_() {
    if (auto* controller = getPlayer()->getCharacterController())
        controller->setGravityFactor(1.0f);
    getPlayer()->_2098 = 1.0f;
}

void PlayerSitWait::loadParams_() {
    getStaticParam(&mAutoRecoverRate_s, "AutoRecoverRate");
    getStaticParam(&mEnergyAutoRecover_s, "EnergyAutoRecover");
}

void PlayerSitWait::calc_() {
    getPlayer()->stopMoving();
    getPlayer()->actionCommon();
    getPlayer()->_1cb0 = 0;
    getPlayer()->addPendingStaminaDeltaPerFrame(*mEnergyAutoRecover_s, false);
    if (isPlayerActionButtonTrig(getPlayer()->mInputMaybe, 14)) {
        ui::sub_7100A95F5C(getPlayer()->_1cb0);
        setFinished();
    }
}

}  // namespace uking::action
