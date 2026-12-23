#include "Game/Actor/Action/actionHorseRideShoot.h"
#include "Game/Actor/AI/aiActorUtil.h"

namespace uking::action {

HorseRideShoot::HorseRideShoot(const InitArg& arg) : HorseRideBase(arg) {}

HorseRideShoot::~HorseRideShoot() = default;

bool HorseRideShoot::init_(sead::Heap* heap) {
    return HorseRideBase::init_(heap);
}

void HorseRideShoot::enter_(ksys::act::ai::InlineParamPack* params) {
    HorseRideBase::enter_(params);
    setASAndSyncSecondSlot(mASName_s.cstr(), true);
    setBoneControlLookAtPosFlag(*mTargetPos_d);
    _78 = false;
}

void HorseRideShoot::leave_() {
    ai::clearBoneControlNeckOnlyLookAtMaybe(mActor);
    clearBoneControlLookAtAndPosFlag();
    HorseRideBase::leave_();
}

void HorseRideShoot::loadParams_() {
    HorseRideBase::loadParams_();
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mOffsetRangeMin_s, "OffsetRangeMin");
    getStaticParam(&mOffsetRangeMax_s, "OffsetRangeMax");
    getStaticParam(&mOffsetRateByDist_s, "OffsetRateByDist");
    getStaticParam(&mOffsetRangeMinOutOfScreen_s, "OffsetRangeMinOutOfScreen");
    getStaticParam(&mOffsetRangeMaxOutOfScreen_s, "OffsetRangeMaxOutOfScreen");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void HorseRideShoot::calc_() {
    HorseRideBase::calc_();
}

}  // namespace uking::action
