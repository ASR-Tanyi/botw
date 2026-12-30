#include "Game/Actor/Action/actionPlayASForTimelineWithSword.h"
#include "Game/Actor/actCombatActor.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActorWeapons.h"

namespace uking::action {

static void setWeaponHolstered(act::CombatActor* actor, s32 idx, bool holstered) {
    actor->getWeapons()->getSlot(idx).is_holstered = holstered;
}

PlayASForTimelineWithSword::PlayASForTimelineWithSword(const InitArg& arg)
    : PlayASForTimeline(arg) {}

void PlayASForTimelineWithSword::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayASForTimeline::enter_(params);
}

void PlayASForTimelineWithSword::leave_() {
    PlayASForTimeline::leave_();
    if (auto* actor = sead::DynamicCast<act::CombatActor>(mActor)) {
        if (*mIsHold_d)
            setWeaponHolstered(actor, 0, true);
        else
            setWeaponHolstered(actor, 0, false);
    }
}

void PlayASForTimelineWithSword::loadParams_() {
    PlayASForTimeline::loadParams_();
    getDynamicParam(&mIsHold_d, "IsHold");
}

void PlayASForTimelineWithSword::calc_() {
    PlayASForTimeline::calc_();

    if (mActor->getASList()->checkEvent(0x53, nullptr, 0, 0, &ksys::as::ASPlayer::checkTriggerEvent,
                                        true)) {
        if (auto* actor = sead::DynamicCast<act::CombatActor>(mActor)) {
            setWeaponHolstered(actor, 0, false);
        }
    }
    if (mActor->getASList()->checkEvent(0x54, nullptr, 0, 0, &ksys::as::ASPlayer::checkTriggerEvent,
                                        true)) {
        if (auto* actor = sead::DynamicCast<act::CombatActor>(mActor)) {
            setWeaponHolstered(actor, 0, true);
        }
    }
}

}  // namespace uking::action
