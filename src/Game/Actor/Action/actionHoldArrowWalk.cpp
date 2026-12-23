#include "Game/Actor/Action/actionHoldArrowWalk.h"
#include "Game/Actor/Action/actionWeaponRequest.h"

namespace uking::action {

HoldArrowWalk::HoldArrowWalk(const InitArg& arg) : MoveBase(arg) {}

HoldArrowWalk::~HoldArrowWalk() = default;

void HoldArrowWalk::enter_(ksys::act::ai::InlineParamPack* params) {
    MoveBase::enter_(params);
    playAS("BowBattleWalk", false, 0, 0, -1.0f);
    requestWeaponAction(mActor, *mHoldWeaponIdx_s, 4);
}

void HoldArrowWalk::leave_() {
    MoveBase::leave_();
    requestWeaponAction(mActor, *mHoldWeaponIdx_s, 5);
}

void HoldArrowWalk::loadParams_() {
    MoveBase::loadParams_();
    getStaticParam(&mHoldWeaponIdx_s, "HoldWeaponIdx");
}

void HoldArrowWalk::calc_() {
    MoveBase::calc_();
    requestWeaponAction(mActor, *mHoldWeaponIdx_s, 4);
}

}  // namespace uking::action
