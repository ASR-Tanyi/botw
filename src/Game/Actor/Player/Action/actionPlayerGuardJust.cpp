#include "Game/Actor/Player/Action/actionPlayerGuardJust.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actWeapon.h"

namespace uking::action {

PlayerGuardJust::PlayerGuardJust(const InitArg& arg) : PlayerAction(arg) {}

void PlayerGuardJust::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    getPlayer()->_cec.set(0x10000000);
    getPlayer()->_cf4.set(0x4000000);
    getPlayer()->switchToAnimSequenceMaybe("GuardJust", true, -1.0f);
}

void PlayerGuardJust::leave_() {
    auto* player = getPlayer();
    const s32 weapon_idx = act::getPlayerShieldSlotIndex(player);
    act::WeaponAttackRequest request;
    request.type = 1;
    ai::setEquippedWeaponAttackRequest(player, weapon_idx, request);
    getPlayer()->_c40.reset(0x20);
    getPlayer()->_c40.reset(0x10000);
    getPlayer()->stopMoving();
    getPlayer()->_1d70.reset(0);
}

void PlayerGuardJust::loadParams_() {
    getStaticParam(&mForceSlowTime_s, "ForceSlowTime");
}

void PlayerGuardJust::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
