#include "Game/Actor/Action/actionUnarmedAttack.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

UnarmedAttack::UnarmedAttack(const InitArg& arg) : ActionEx(arg) {}

void UnarmedAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    ActionEx::enter_(params);
}

void UnarmedAttack::leave_() {
    ActionEx::leave_();
}

void UnarmedAttack::loadParams_() {
    if (!mActor->getParam())
        return;

    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mAtRigidBodyName_s, "AtRigidBodyName");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mRotAngle_s, "RotAngle");
    getStaticParam(&mSpeedStopRatio_s, "SpeedStopRatio");
    getStaticParam(&mRotSpeedStopRatio_s, "RotSpeedStopRatio");
    getStaticParam(&mJustAvoidCheckLength_s, "JustAvoidCheckLength");
    getStaticParam(&mJustAvoidCheckAngle_s, "JustAvoidCheckAngle");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mIsIgnoreSmallHit_s, "IsIgnoreSmallHit");
}

void UnarmedAttack::calc_() {
    ActionEx::calc_();
}

}  // namespace uking::action
