#include "Game/Actor/Action/actionFlyingBirdDie.h"
#include "Game/Actor/actActorUtil.h"

namespace uking::action {

FlyingBirdDie::FlyingBirdDie(const InitArg& arg) : FlyingActorDamageBase(arg) {}

FlyingBirdDie::~FlyingBirdDie() = default;

bool FlyingBirdDie::init_(sead::Heap* heap) {
    return FlyingActorDamageBase::init_(heap);
}

void FlyingBirdDie::enter_(ksys::act::ai::InlineParamPack* params) {
    mTimer = ksys::Timer(*mEnableHitGroundCheckTimer_s, *mEnableHitGroundCheckTimer_s);
    mIsFallStarted = false;
    FlyingActorDamageBase::enter_(params);
    act::disableAttClientsAndTgtBodyContact(mActor);
}

void FlyingBirdDie::leave_() {
    FlyingActorDamageBase::leave_();
}

void FlyingBirdDie::loadParams_() {
    FlyingActorDamageBase::loadParams_();
    getStaticParam(&mEnableHitGroundCheckTimer_s, "EnableHitGroundCheckTimer");
    getStaticParam(&mIsChangeStateFallOnce_s, "IsChangeStateFallOnce");
}

void FlyingBirdDie::calc_() {
    FlyingActorDamageBase::calc_();
}

void FlyingBirdDie::onFallStart() {
    if (*mIsChangeStateFallOnce_s)
        mIsFallStarted = true;
}

bool FlyingBirdDie::isOnGround() {
    if (mIsFallStarted && mIsOnGround)
        return true;

    if (mTimer.value <= sead::Mathf::epsilon())
        return FlyingActorDamageBase::isOnGround();

    mTimer.update();
    if (mTimer.value <= sead::Mathf::epsilon())
        return FlyingActorDamageBase::isOnGround();
    return false;
}

}  // namespace uking::action
