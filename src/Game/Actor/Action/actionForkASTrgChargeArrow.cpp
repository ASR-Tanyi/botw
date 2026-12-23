#include "Game/Actor/Action/actionForkASTrgChargeArrow.h"
#include "Game/Actor/Action/actionWeaponRequest.h"

namespace uking::action {

ForkASTrgChargeArrow::ForkASTrgChargeArrow(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForkASTrgChargeArrow::~ForkASTrgChargeArrow() = default;

bool ForkASTrgChargeArrow::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkASTrgChargeArrow::enter_(ksys::act::ai::InlineParamPack* params) {
    mState = 0;
}

void ForkASTrgChargeArrow::leave_() {
    requestWeaponAction(mActor, *mWeaponIdx_s, 5);
}

void ForkASTrgChargeArrow::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mIsEndState_s, "IsEndState");
    getStaticParam(&mSeqBank_s, "SeqBank");
    getStaticParam(&mTargetBone_s, "TargetBone");
}

void ForkASTrgChargeArrow::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
