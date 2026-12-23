#include "Game/Actor/Behavior/behaviorNoSensorBombLandNoise.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/System/Timer.h"

namespace uking::behavior {

NoSensorBombLandNoise::NoSensorBombLandNoise(const InitArg& arg) : NoSensorNoiseBase(arg) {}

NoSensorBombLandNoise::~NoSensorBombLandNoise() = default;

bool NoSensorBombLandNoise::init_(sead::Heap* heap) {
    return true;
}

void NoSensorBombLandNoise::enter() {
    stopNoise();
    mNoNoiseTimer = *mNoNoiseFrame_s;
    mIsLandingNoise = false;
}

void NoSensorBombLandNoise::calc() {
    const bool is_on_ground =
        uking::act::isBgGroundHit(mActor, false) || uking::act::hasSteepContact(mActor, false);
    mIsLandingNoise = is_on_ground && !mIsOnGround;

    if (mNoNoiseTimer > 0.0f) {
        ksys::Timer::update(&mNoNoiseTimer, -1.0f);
    } else if (mIsLandingNoise) {
        startNoise();
    } else if (is_on_ground && mActor->getVelocity().length() > *mNoiseSpeed_s) {
        startNoise();
    } else {
        stopNoise();
    }

    NoSensorNoiseBase::calc();
    mIsOnGround = is_on_ground;
}

void NoSensorBombLandNoise::leave() {
    NoSensorNoiseBase::leave();
}

void NoSensorBombLandNoise::loadParams() {
    NoSensorNoiseBase::loadParams();
    getStaticParam(&mNoNoiseFrame_s, "NoNoiseFrame");
    getStaticParam(&mLandNoiseValue_s, "LandNoiseValue");
    getStaticParam(&mNoiseSpeed_s, "NoiseSpeed");
}

f32 NoSensorBombLandNoise::getNoiseLevel() const {
    return mIsLandingNoise ? *mNoiseValue_s : *mLandNoiseValue_s;
}

}  // namespace uking::behavior
