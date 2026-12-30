#include "Game/Actor/Action/actionPlayASForDemoWithSword.h"
#include "Game/Actor/actCombatActor.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActorWeapons.h"

namespace uking::action {

PlayASForDemoWithSword::PlayASForDemoWithSword(const InitArg& arg) : PlayASForDemo(arg) {}

void PlayASForDemoWithSword::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayASForDemo::enter_(params);
}

void PlayASForDemoWithSword::leave_() {
    PlayASForDemo::leave_();
    if (auto* actor = sead::DynamicCast<act::CombatActor>(mActor)) {
        if (*mIsHold_d) {
            actor->getWeapons()->getSlot(0).is_holstered = true;
            if (actor->getWeapons()->getSlot(1).link.hasProc())
                actor->getWeapons()->getSlot(1).is_holstered = true;
        } else {
            actor->getWeapons()->getSlot(0).is_holstered = false;
            if (actor->getWeapons()->getSlot(1).link.hasProc())
                actor->getWeapons()->getSlot(1).is_holstered = false;
        }
    }
}

void PlayASForDemoWithSword::loadParams_() {
    PlayASForDemo::loadParams_();
    getDynamicParam(&mIsHold_d, "IsHold");
}

void PlayASForDemoWithSword::calc_() {
    PlayASForDemo::calc_();

    if (mActor->getASList()->checkEvent(0x53, nullptr, 0, 0, &ksys::as::ASPlayer::checkTriggerEvent,
                                        true)) {
        if (auto* actor = sead::DynamicCast<act::CombatActor>(mActor)) {
            actor->getWeapons()->getSlot(0).is_holstered = false;
            if (actor->getWeapons()->getSlot(1).link.hasProc())
                actor->getWeapons()->getSlot(1).is_holstered = false;
        }
    }
    if (mActor->getASList()->checkEvent(0x54, nullptr, 0, 0, &ksys::as::ASPlayer::checkTriggerEvent,
                                        true)) {
        if (auto* actor = sead::DynamicCast<act::CombatActor>(mActor)) {
            actor->getWeapons()->getSlot(0).is_holstered = true;
            if (actor->getWeapons()->getSlot(1).link.hasProc())
                actor->getWeapons()->getSlot(1).is_holstered = true;
        }
    }
}

}  // namespace uking::action
