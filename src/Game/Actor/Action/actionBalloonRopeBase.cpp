#include "Game/Actor/Action/actionBalloonRopeBase.h"
#include <math/seadMathCalcCommon.h>
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

BalloonRopeBase::BalloonRopeBase(const InitArg& arg) : BalloonBase(arg) {}

BalloonRopeBase::~BalloonRopeBase() = default;

bool BalloonRopeBase::init_(sead::Heap* heap) {
    return BalloonBase::init_(heap);
}

void BalloonRopeBase::enter_(ksys::act::ai::InlineParamPack* params) {
    BalloonBase::enter_(params);
}

void BalloonRopeBase::leave_() {
    BalloonBase::leave_();
    setGravityFactor(1.0f);
    auto* actor = mActor;
    if (actor->getConnectedCalcChild())
        actor->resetConnectedCalcChild(false);
}

void BalloonRopeBase::loadParams_() {
    BalloonBase::loadParams_();
    getStaticParam(&mConnectReleaseTimer_s, "ConnectReleaseTimer");
    getStaticParam(&mClampWindForceScale_s, "ClampWindForceScale");
    getStaticParam(&mReduceVel_s, "ReduceVel");
    getDynamicParam(&mConnectRigidName_d, "ConnectRigidName");
    getDynamicParam(&mConnectRigidOffset_d, "ConnectRigidOffset");
    getDynamicParam(&mRopeActorHandle_d, "RopeActorHandle");
}

void BalloonRopeBase::calc_() {
    BalloonBase::calc_();
}

f32 BalloonRopeBase::getWindSpeedY() {
    const f32 min = -*mClampWindForceScale_s;
    return sead::Mathf::clamp(BalloonBase::getWindSpeedY(), min, *mClampWindForceScale_s);
}

f32 BalloonRopeBase::chaseRiseSpeed(f32 speed, f32 target_speed, f32 step) {
    if (speed < target_speed) {
        const f32 new_speed = step * 0.2f + speed;
        if (new_speed >= target_speed || new_speed < speed)
            return target_speed;
        return new_speed;
    }
    if (speed > target_speed) {
        const f32 new_speed = speed + step * -0.1f;
        if (new_speed <= target_speed || new_speed > speed)
            return target_speed;
        return new_speed;
    }
    return speed;
}

}  // namespace uking::action
