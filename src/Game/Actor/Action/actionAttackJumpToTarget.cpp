#include "Game/Actor/Action/actionAttackJumpToTarget.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/Action/actionWeaponRequest.h"

namespace uking::action {

AttackJumpToTarget::AttackJumpToTarget(const InitArg& arg) : JumpToTarget(arg) {}

AttackJumpToTarget::~AttackJumpToTarget() = default;

void AttackJumpToTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    JumpToTarget::enter_(params);
}

void AttackJumpToTarget::leave_() {
    JumpToTarget::leave_();
    ai::removeDamageCallback(mActor, &_108);
    requestWeaponAttackEnd(mActor, *mWeaponIdx_s);
}

void AttackJumpToTarget::loadParams_() {
    JumpToTarget::loadParams_();
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mJustAvoidSideDist_s, "JustAvoidSideDist");
    getStaticParam(&mJustAvoidBackDist_s, "JustAvoidBackDist");
    getStaticParam(&mJustAvoidAngle_s, "JustAvoidAngle");
    getStaticParam(&mIsIgnoreSmallHit_s, "IsIgnoreSmallHit");
    getStaticParam(&mPosOffsetDist_s, "PosOffsetDist");
    getStaticParam(&mIsCheckNoChangeAS_s, "IsCheckNoChangeAS");
}

void AttackJumpToTarget::calc_() {
    JumpToTarget::calc_();
}

const sead::Vector3f& AttackJumpToTarget::getTargetPosOffset() const {
    return mTargetPosOffset;
}

}  // namespace uking::action
