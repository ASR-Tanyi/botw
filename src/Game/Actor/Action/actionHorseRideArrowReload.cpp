#include "Game/Actor/Action/actionHorseRideArrowReload.h"
#include "Game/Actor/Action/actionWeaponRequest.h"

namespace uking::action {

HorseRideArrowReload::HorseRideArrowReload(const InitArg& arg) : HorseRideBase(arg) {}

HorseRideArrowReload::~HorseRideArrowReload() = default;

bool HorseRideArrowReload::init_(sead::Heap* heap) {
    return HorseRideBase::init_(heap);
}

void HorseRideArrowReload::enter_(ksys::act::ai::InlineParamPack* params) {
    HorseRideBase::enter_(params);
    setASAndSyncSecondSlot(mASName_s.cstr(), true);
    requestWeaponAction(mActor, *mWeaponIdx_s, 4);
}

void HorseRideArrowReload::leave_() {
    HorseRideBase::leave_();
    clearBoneControlLookAtAndPosFlag();
    requestWeaponAction(mActor, *mWeaponIdx_s, 5);
}

void HorseRideArrowReload::loadParams_() {
    HorseRideBase::loadParams_();
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mRotRatio_s, "RotRatio");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void HorseRideArrowReload::calc_() {
    HorseRideBase::calc_();
}

}  // namespace uking::action
