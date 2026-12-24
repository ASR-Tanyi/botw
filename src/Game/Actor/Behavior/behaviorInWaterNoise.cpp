#include "Game/Actor/Behavior/behaviorInWaterNoise.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

InWaterNoise::InWaterNoise(const InitArg& arg) : NoiseWithSensor(arg) {}

InWaterNoise::~InWaterNoise() = default;

void InWaterNoise::enter() {
    NoiseWithSensor::enter();
}

// NON_MATCHING: the two flags are checked with cmp + ccmp in the original code
void InWaterNoise::calc() {
    const bool x = mActor->get690();
    const bool y = mActor->get68f();
    if (!x && !y)
        stopNoise();
    else
        startNoise();
    NoiseWithSensor::calc();
}

void InWaterNoise::leave() {
    NoiseWithSensor::leave();
}

void InWaterNoise::loadParams() {
    NoiseWithSensor::loadParams();
}

}  // namespace uking::behavior
