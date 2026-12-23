#include "Game/Actor/Behavior/behaviorNoiseWithSensor.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

NoiseWithSensor::NoiseWithSensor(const InitArg& arg) : NoSensorNoiseBase(arg) {}

NoiseWithSensor::~NoiseWithSensor() {
    mTerror.finalize();
}

void NoiseWithSensor::loadParams() {
    NoSensorNoiseBase::loadParams();
    getStaticParam(&mSensorRadius_s, "SensorRadius");
}

bool NoiseWithSensor::init_(sead::Heap* heap) {
    return mTerror.init(heap);
}

void NoiseWithSensor::enter() {
    if (auto* holder = mActor->getAwarenessSourceHolder()) {
        mTerror.setRadius(*mSensorRadius_s);
        holder->addTerror(&mTerror);
    }
    stopNoise();
}

void NoiseWithSensor::calc() {
    NoSensorNoiseBase::calc();
}

void NoiseWithSensor::leave() {
    unregisterTerror();
    NoSensorNoiseBase::leave();
}

void NoiseWithSensor::unregisterTerror() {
    if (auto* holder = mActor->getAwarenessSourceHolder())
        holder->removeTerror(&mTerror);
}

}  // namespace uking::behavior
