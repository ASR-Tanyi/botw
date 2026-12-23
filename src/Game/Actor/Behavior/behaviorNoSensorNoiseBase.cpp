#include "Game/Actor/Behavior/behaviorNoSensorNoiseBase.h"
#include "Game/Actor/AI/aiActorUtil.h"

namespace uking::behavior {

NoSensorNoiseBase::NoSensorNoiseBase(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

void NoSensorNoiseBase::loadParams() {
    getStaticParam(&mNoiseValue_s, "NoiseValue");
    getStaticParam(&mIsShock_s, "IsShock");
}

void NoSensorNoiseBase::calc() {
    if (mIsNoiseEnabled)
        uking::ai::emitNoise(mActor, getNoiseLevel(), 1, *mIsShock_s);
}

void NoSensorNoiseBase::leave() {
    mIsNoiseEnabled = false;
}

void NoSensorNoiseBase::stopNoise() {
    mIsNoiseEnabled = false;
}

void NoSensorNoiseBase::startNoise() {
    mIsNoiseEnabled = true;
}

}  // namespace uking::behavior
