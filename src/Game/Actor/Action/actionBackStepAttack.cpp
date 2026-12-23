#include "Game/Actor/Action/actionBackStepAttack.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/Action/actionWeaponRequest.h"

namespace uking::action {

BackStepAttack::BackStepAttack(const InitArg& arg) : BackStepBase(arg) {}

void BackStepAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    BackStepBase::enter_(params);
    _138 = -1;
    ai::addDamageCallback(mActor, 4, &_d8);
}

void BackStepAttack::leave_() {
    BackStepBase::leave_();
    ai::removeDamageCallback(mActor, &_d8);
    requestWeaponAttackEnd(mActor, *mWeaponIdx_s);
}

void BackStepAttack::loadParams_() {
    BackStepBase::loadParams_();
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mMoveDist_s, "MoveDist");
    getStaticParam(&mJustAvoidSideDist_s, "JustAvoidSideDist");
    getStaticParam(&mJustAvoidBackDist_s, "JustAvoidBackDist");
    getStaticParam(&mJustAvoidAngle_s, "JustAvoidAngle");
}

void BackStepAttack::calc_() {
    BackStepBase::calc_();
}

void BackStepAttack::playStartAS() {
    playAS("BackStepStart", false, 0, 0, -1.0f);
}

void BackStepAttack::playLoopAS() {
    playAS("BackStep", false, 0, 0, -1.0f);
}

void BackStepAttack::playPreLandAS() {
    playAS("BackStepPreLand", false, 0, 0, -1.0f);
}

void BackStepAttack::playEndAS() {
    playAS("AttackStep", false, 0, 0, -1.0f);
}

}  // namespace uking::action
