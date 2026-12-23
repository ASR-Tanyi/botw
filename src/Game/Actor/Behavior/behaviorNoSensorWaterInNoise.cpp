#include "Game/Actor/Behavior/behaviorNoSensorWaterInNoise.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

NoSensorWaterInNoise::NoSensorWaterInNoise(const InitArg& arg) : NoSensorNoiseBase(arg) {}

void NoSensorWaterInNoise::enter() {
    mIsInWater = false;
}

void NoSensorWaterInNoise::calc() {
    NoSensorNoiseBase::calc();

    const bool is_in_water = mActor->get68f();
    if (!is_in_water || mIsInWater)
        stopNoise();
    else
        startNoise();
    mIsInWater = is_in_water;
}

}  // namespace uking::behavior
