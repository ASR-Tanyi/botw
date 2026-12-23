#include "Game/Actor/Behavior/behaviorPlayerLandNoiseBase.h"
#include "Game/Actor/actActorUtil.h"

namespace uking::behavior {

PlayerLandNoiseBase::PlayerLandNoiseBase(const InitArg& arg) : NoiseWithSensor(arg) {}

void PlayerLandNoiseBase::enter() {
    NoiseWithSensor::enter();
    mIsOnGround = false;
}

void PlayerLandNoiseBase::calc() {
    NoiseWithSensor::calc();

    const bool is_on_ground =
        uking::act::isBgGroundHit(mActor, false) || uking::act::hasSteepContact(mActor, false);
    if (is_on_ground && !mIsOnGround)
        startNoise();
    else
        stopNoise();
    mIsOnGround = is_on_ground;
}

}  // namespace uking::behavior
