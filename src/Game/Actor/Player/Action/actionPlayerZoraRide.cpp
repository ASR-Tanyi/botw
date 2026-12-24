#include "Game/Actor/Player/Action/actionPlayerZoraRide.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actWeapon.h"

namespace uking::action {

PlayerZoraRide::PlayerZoraRide(const InitArg& arg) : PlayerAction(arg) {
    mTimer.reset(0.0f);
}

PlayerZoraRide::~PlayerZoraRide() = default;

void PlayerZoraRide::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

void PlayerZoraRide::leave_() {
    getPlayer()->_14c0 = false;
    getPlayer()->_c48.reset(0x100);
    auto* player = getPlayer();
    const s32 weapon_idx = act::getPlayerSwordSlotIndex(player);
    act::WeaponAttackRequest request;
    request.type = 1;
    ai::setEquippedWeaponAttackRequest(player, weapon_idx, request);
}

void PlayerZoraRide::loadParams_() {
    getStaticParam(&mLowerAngleWaitTime_s, "LowerAngleWaitTime");
    getStaticParam(&mAimAngleAddApplyAngle_s, "AimAngleAddApplyAngle");
    getStaticParam(&mAimAngleAdd_s, "AimAngleAdd");
    getStaticParam(&mAimAngleAddApplySpeed_s, "AimAngleAddApplySpeed");
}

void PlayerZoraRide::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
