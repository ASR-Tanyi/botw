#include "Game/Actor/Player/Action/actionPlayerCutDash.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actWeapon.h"

namespace uking::action {

PlayerCutDash::PlayerCutDash(const InitArg& arg) : PlayerAction(arg) {}

void PlayerCutDash::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
}

void PlayerCutDash::leave_() {
    getPlayer()->_14c0 = false;
    auto* actor = mActor;
    const s32 weapon_idx = act::getPlayerSwordSlotIndex(actor);
    act::WeaponAttackRequest request;
    request.type = 1;
    ai::setEquippedWeaponAttackRequest(actor, weapon_idx, request);
}

void PlayerCutDash::loadParams_() {
    getStaticParam(&mSearchAngle_s, "SearchAngle");
}

void PlayerCutDash::calc_() {
    PlayerAction::calc_();
}

}  // namespace uking::action
