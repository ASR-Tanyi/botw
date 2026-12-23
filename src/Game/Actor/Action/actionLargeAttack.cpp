#include "Game/Actor/Action/actionLargeAttack.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actActorUtil.h"

namespace uking::action {

LargeAttack::LargeAttack(const InitArg& arg) : ActionEx(arg) {}

void LargeAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    act::initActorRotationMatrix(&mRotMtx, mActor);
    _b0 = 0;
    playAS("LargeAttack", false, 0, 0, -1.0f);
    ai::addDamageCallback(mActor, 4, &mDamageCallback);
}

void LargeAttack::leave_() {
    ActionEx::leave_();
}

void LargeAttack::loadParams_() {
    getStaticParam(&mRotSpd_s, "RotSpd");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mAttackRatio_s, "AttackRatio");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mJustAvoidSideDist_s, "JustAvoidSideDist");
    getStaticParam(&mJustAvoidBackDist_s, "JustAvoidBackDist");
    getStaticParam(&mJustAvoidAngle_s, "JustAvoidAngle");
}

void LargeAttack::calc_() {
    ActionEx::calc_();
}

}  // namespace uking::action
