#include "Game/Actor/Action/actionBackWalkBase.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

BackWalkBase::BackWalkBase(const InitArg& arg) : ActionEx(arg) {}

void BackWalkBase::enter_(ksys::act::ai::InlineParamPack* params) {
    if (!mActor->getCharacterController())
        return;

    mTimer = ksys::Timer(*mTime_s, *mTime_s);
    _a4 = ksys::Timer(20.0f, 20.0f);
    act::initActorRotationMatrix2(&mRotMtx, mActor);
    mRotSpeed.value = mRotSpeed.prev_value = mActor->getAngVelocity().length();
    mFlags.set(Flag::Changeable);
}

void BackWalkBase::leave_() {
    ActionEx::leave_();
}

void BackWalkBase::loadParams_() {
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mRotAddRatio_s, "RotAddRatio");
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mFinishDist_s, "FinishDist");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mDecelRatio_s, "DecelRatio");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mIsCliffCheck_s, "IsCliffCheck");
}

void BackWalkBase::calc_() {
    ActionEx::calc_();
}

}  // namespace uking::action
