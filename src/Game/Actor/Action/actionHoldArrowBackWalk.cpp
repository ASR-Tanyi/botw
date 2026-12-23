#include "Game/Actor/Action/actionHoldArrowBackWalk.h"
#include "Game/Actor/Action/actionWeaponRequest.h"

namespace uking::action {

HoldArrowBackWalk::HoldArrowBackWalk(const InitArg& arg) : NormalBackWalk(arg) {}

void HoldArrowBackWalk::enter_(ksys::act::ai::InlineParamPack* params) {
    NormalBackWalk::enter_(params);
    playAS("BowBackWalk", false, 0, 0, -1.0f);
    requestWeaponAction(mActor, *mHoldWeaponIdx_s, 4);
}

void HoldArrowBackWalk::leave_() {
    NormalBackWalk::leave_();
    requestWeaponAction(mActor, *mHoldWeaponIdx_s, 5);
}

void HoldArrowBackWalk::loadParams_() {
    NormalBackWalk::loadParams_();
    getStaticParam(&mHoldWeaponIdx_s, "HoldWeaponIdx");
}

void HoldArrowBackWalk::calc_() {
    NormalBackWalk::calc_();
    requestWeaponAction(mActor, *mHoldWeaponIdx_s, 4);
}

}  // namespace uking::action
