#include "Game/Actor/Player/Action/actionPlayerSwimDash.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

PlayerSwimDash::PlayerSwimDash(const InitArg& arg) : PlayerAction(arg) {}

void PlayerSwimDash::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    getPlayer()->_cec.set(0x400);
    getPlayer()->_cec.set(0x800);
    getPlayer()->_cec.set(0x10);
    getPlayer()->_cf4.set(0x80);
    getPlayer()->_cf4.set(0x80000000);
    getPlayer()->switchToAnimSequenceMaybe("SwimDash", true, -1.0f);
    auto* player = getPlayer();
    player->decreaseStaminaForActionImpl(*mEnergyDash_s * player->getArmorSwimStaminaRateMaybe());
    getPlayer()->_17f0 = false;
    getPlayer()->_17f1 = false;
}

// NON_MATCHING: the original copies the velocity onto itself before checking it
void PlayerSwimDash::leave_() {
    getPlayer()->_14c0 = false;
    if (auto* controller = getPlayer()->getCharacterController()) {
        sead::Vector3f velocity;
        controller->getLinearVelocity(&velocity);
        if (velocity.y > 0) {
            velocity.y = 0;
            controller->setLinearVelocity(velocity);
        }
    }
}

void PlayerSwimDash::loadParams_() {
    getStaticParam(&mEnergyDash_s, "EnergyDash");
}

void PlayerSwimDash::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
