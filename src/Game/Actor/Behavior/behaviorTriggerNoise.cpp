#include "Game/Actor/Behavior/behaviorTriggerNoise.h"

namespace uking::behavior {

TriggerNoise::TriggerNoise(const InitArg& arg) : NoiseWithSensor(arg) {}

void TriggerNoise::enter() {
    NoiseWithSensor::enter();
    mIsFirstCalc = true;
    mIsStopped = false;
    startNoise();
}

void TriggerNoise::calc() {
    NoiseWithSensor::calc();
    if (!mIsFirstCalc && !mIsStopped) {
        stopNoise();
        unregisterTerror();
        mIsStopped = true;
    }
    mIsFirstCalc = false;
}

}  // namespace uking::behavior
