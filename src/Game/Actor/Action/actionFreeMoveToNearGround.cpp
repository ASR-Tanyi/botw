#include "Game/Actor/Action/actionFreeMoveToNearGround.h"
#include <math/seadMathCalcCommon.h>

namespace uking::action {

FreeMoveToNearGround::FreeMoveToNearGround(const InitArg& arg) : FreeMoveToTarget(arg) {}

FreeMoveToNearGround::~FreeMoveToNearGround() = default;

bool FreeMoveToNearGround::init_(sead::Heap* heap) {
    return FreeMoveToTarget::init_(heap);
}

// NON_MATCHING: the stores are merged differently
void FreeMoveToNearGround::enter_(ksys::act::ai::InlineParamPack* params) {
    mCurrentMoveSpeed = 0;
    FreeMoveToTarget::enter_(params);
    mTimer.reset(45.0f);
    _ec.value = _ec.prev_value = 1.0f;
}

void FreeMoveToNearGround::leave_() {
    FreeMoveToTarget::leave_();
}

void FreeMoveToNearGround::loadParams_() {
    FreeMoveToTarget::loadParams_();
    getStaticParam(&mReduceSpeedRateWithWind_s, "ReduceSpeedRateWithWind");
    getStaticParam(&mWindVelocityLimit4Reduce_s, "WindVelocityLimit4Reduce");
}

void FreeMoveToNearGround::calc_() {
    FreeMoveToTarget::calc_();

    sead::Vector3f dir;
    if (getGroundContactDir(&dir)) {
        mTimer.update();
        if (mTimer.value <= sead::Mathf::epsilon())
            setFailed();
        else if (mTimer.value < 30.0f)
            mMoveDir = dir;
    } else {
        mTimer.reset(45.0f);
    }
}

f32 FreeMoveToNearGround::getMoveSpeed() {
    return mCurrentMoveSpeed;
}

}  // namespace uking::action
