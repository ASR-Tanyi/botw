#include "Game/Actor/Action/actionAttackPartBindASController.h"
#include "Game/Actor/Action/actionWeaponRequest.h"
#include "Game/Actor/actCombatActor.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActorWeapons.h"
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

AttackPartBindASController::AttackPartBindASController(ksys::act::ai::ActionBase* action)
    : AttackASController(action) {}

void AttackPartBindASController::enter(ksys::act::ai::InlineParamPack* params) {
    if (auto* actor = sead::DynamicCast<act::CombatActor>(mAction->getActor())) {
        const s32 weapon_idx = *mWeaponIdx_s;
        auto* weapon =
            sead::DynamicCast<act::Weapon>(actor->getWeapons()->getEquippedWeapon(weapon_idx));
        if (weapon) {
            mAction->getActor()->getASList()->goLimpFromHeadShotMaybe(0x2c, weapon->getProfile(),
                                                                      0);
            requestWeaponAction(mAction->getActor(), *mWeaponIdx_s, 1);
        }
    }
    AttackASController::enter(params);
}

void AttackPartBindASController::loadWeaponIdxParam() {
    getDynamicParam(const_cast<s32**>(&mWeaponIdx_s), "DynWeaponIdx");
}

bool AttackPartBindASController::checkAttackStartASEvent(ksys::as::ASEventInfo* info) {
    auto* as_list = mAction->getActor()->getASList();
    return as_list &&
           as_list->checkEvent(3, info, mASSlot, 0, &ksys::as::ASPlayer::checkHoldEventStart, true);
}

bool AttackPartBindASController::checkAttackEndASEvent() {
    auto* as_list = mAction->getActor()->getASList();
    return as_list && as_list->checkEvent(3, nullptr, mASSlot, 0,
                                          &ksys::as::ASPlayer::checkHoldEventEnd, true);
}

}  // namespace uking::action
