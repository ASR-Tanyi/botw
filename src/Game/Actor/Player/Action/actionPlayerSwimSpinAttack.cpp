#include "Game/Actor/Player/Action/actionPlayerSwimSpinAttack.h"
#include "Game/Actor/actSensorUtil.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"

namespace uking::action {

PlayerSwimSpinAttack::PlayerSwimSpinAttack(const InitArg& arg) : PlayerAction(arg) {}

void PlayerSwimSpinAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    getPlayer()->_cec.set(0x400);
    getPlayer()->_cec.set(0x800);
    getPlayer()->_cf4.set(0x80);
    getPlayer()->_cf4.set(0x80000000);
    getPlayer()->switchToAnimSequenceMaybe("SwimAttack", true, -1.0f);
    auto* player = getPlayer();
    player->decreaseStaminaForActionImpl(*mEnergyDash_s * player->getArmorSwimStaminaRateMaybe());
    getPlayer()->_17f0 = false;
    getPlayer()->_17f1 = false;
}

void PlayerSwimSpinAttack::leave_() {
    getPlayer()->_14c0 = false;
    if (auto* body_set = getPlayer()->getPhysics()->findRigidBodySet(act::getStr_Atk())) {
        if (auto* body = body_set->findBodyByHavokName("AtkPlayerBody"))
            body->removeFromWorld();
    }
}

void PlayerSwimSpinAttack::loadParams_() {
    getStaticParam(&mEnergyDash_s, "EnergyDash");
}

void PlayerSwimSpinAttack::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
