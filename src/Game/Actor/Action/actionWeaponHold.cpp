#include "Game/Actor/Action/actionWeaponHold.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

WeaponHold::WeaponHold(const InitArg& arg) : OnetimeStopASPlay(arg) {}

WeaponHold::~WeaponHold() = default;

bool WeaponHold::init_(sead::Heap* heap) {
    return OnetimeStopASPlay::init_(heap);
}

void WeaponHold::enter_(ksys::act::ai::InlineParamPack* params) {
    OnetimeStopASPlay::enter_(params);
}

void WeaponHold::leave_() {
    OnetimeStopASPlay::leave_();
}

void WeaponHold::loadParams_() {
    OnetimeStopASPlay::loadParams_();
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
}

void WeaponHold::calc_() {
    OnetimeStopASPlay::calc_();
    if (mActor->getASList()->checkEvent(0x54, nullptr, 0, 0, &ksys::as::ASPlayer::checkTriggerEvent,
                                        true)) {
        ai::requestHoldWeapon(mActor, *mWeaponIdx_s);
    }
}

}  // namespace uking::action
