#include "Game/Actor/Player/Action/actionPlayerCutHorseJumpLand.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/AS/ASList.h"

namespace uking::action {

PlayerCutHorseJumpLand::PlayerCutHorseJumpLand(const InitArg& arg) : PlayerAction(arg) {}

// NON_MATCHING: the branches are in a different order
void PlayerCutHorseJumpLand::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);
    getPlayer()->_cec.set(1);
    const s32* life = mActor->getLife();
    if (life && *life <= 0)
        getPlayer()->switchToAnimSequenceMaybe("LandDamage", true, -1.0f);
    else
        getPlayer()->switchToAnimSequenceMaybe("CutJumpLandHorseRide", true, -1.0f);
    getPlayer()->stopMoving();
    getPlayer()->actionCommon();
    getPlayer()->_c50.set(1);
}

void PlayerCutHorseJumpLand::leave_() {
    auto* actor = mActor;
    const s32 weapon_idx = act::getPlayerSwordSlotIndex(actor);
    act::WeaponAttackRequest request;
    request.type = 1;
    ai::setEquippedWeaponAttackRequest(actor, weapon_idx, request);
}

void PlayerCutHorseJumpLand::calc_() {
    if (mActor->getASList()->isFinishedMaybe(0, 0)) {
        setFinished();
        return;
    }
    if (mActor->getASList()->checkEvent(2, nullptr, 0, 0, &ksys::as::ASPlayer::checkHoldEventStart,
                                        true)) {
        getPlayer()->_cec.set(0x8000000);
        mIsChangeable = true;
    }
}

}  // namespace uking::action
