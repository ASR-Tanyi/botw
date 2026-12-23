#include "Game/Actor/Action/actionHoldArrow.h"
#include "Game/Actor/Action/actionWeaponRequest.h"

namespace uking::action {

HoldArrow::HoldArrow(const InitArg& arg) : StopBase(arg) {}

void HoldArrow::enter_(ksys::act::ai::InlineParamPack* params) {
    StopBase::enter_(params);
}

void HoldArrow::leave_() {
    StopBase::leave_();
    requestWeaponAction(mActor, *mWeaponIdx_s, 5);
}

bool HoldArrow::isChangeable() const {
    return true;
}

void HoldArrow::loadParams_() {
    StopBase::loadParams_();
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
}

void HoldArrow::calc_() {
    StopBase::calc_();
    requestWeaponAction(mActor, *mWeaponIdx_s, 4);
}

}  // namespace uking::action
