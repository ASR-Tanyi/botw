#include "Game/Actor/Behavior/behaviorInWaterNoise.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

InWaterNoise::InWaterNoise(const InitArg& arg) : NoiseWithSensor(arg) {}

InWaterNoise::~InWaterNoise() = default;

void InWaterNoise::enter() {
    NoiseWithSensor::enter();
}

void InWaterNoise::calc() {
    if (mActor->get690() || mActor->get68f())
        startNoise();
    else
        stopNoise();

    NoiseWithSensor::calc();
}

void InWaterNoise::leave() {
    NoiseWithSensor::leave();
}

void InWaterNoise::loadParams() {
    NoiseWithSensor::loadParams();
}

}  // namespace uking::behavior
