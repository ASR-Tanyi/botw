#include "Game/Actor/Player/Action/actionPlayerWaterFallJump.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

PlayerWaterFallJump::PlayerWaterFallJump(const InitArg& arg) : PlayerAction(arg) {}

void PlayerWaterFallJump::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    getPlayer()->_cec.set(2);
    getPlayer()->_cf0.set(0x8000);
    getPlayer()->switchToAnimSequenceMaybe("SwimWaterfallJump", true, -1.0f);
    if (auto* controller = getPlayer()->getCharacterController()) {
        controller->sub_7100F5EF08(true);
        if (ksys::gdt::getFlag_Water_Relic_PlayerInBattleArea()) {
            if (getPlayer()->_c48.isOn(0x1000000))
                controller->sub_7100F62B70(*mJumpHeightWithZora_s);
            else
                controller->sub_7100F62B70(*mJumpHeightWaterRemain_s);
        } else {
            controller->sub_7100F62B70(*mJumpHeight_s);
        }
    }
    getPlayer()->setMoveSpeed(*mJumpSpeedF_s);
}

void PlayerWaterFallJump::leave_() {
    getPlayer()->clearMoveStateFlagsMaybe();
}

void PlayerWaterFallJump::loadParams_() {
    getStaticParam(&mJumpSpeedF_s, "JumpSpeedF");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mJumpHeightWaterRemain_s, "JumpHeightWaterRemain");
    getStaticParam(&mJumpHeightWithZora_s, "JumpHeightWithZora");
}

void PlayerWaterFallJump::calc_() {
    getPlayer()->actionCommon();
    if (getPlayer()->getVelocity().y <= 0.01f)
        setFinished();
}

}  // namespace uking::action
