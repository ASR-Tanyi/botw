#include "KingSystem/World/worldActorWorldInfo.h"
#include "KingSystem/Physics/System/physRayCastForRequest.h"
#include "KingSystem/World/worldManager.h"

namespace ksys::world {

ActorWorldInfo::ActorWorldInfo() {
    mTemperature = 23.0f;
    mBaseTemperature.value = 23.0f;
    mBaseTemperature.prev_value = 23.0f;
    mWindDirection = sead::Vector3f::ez;
    mWindSpeed = 0.0f;
    _79 = 0;
    mTemperatureDay = 0.0f;
    mTemperatureNight = 0.0f;
    mPos.set(0, 0, 0);
    mShouldReset = true;
    _7b = false;
}

ActorWorldInfo::~ActorWorldInfo() {
    releaseRayCast();
}

void ActorWorldInfo::reset() {
    _79 = 0;
    mEnvInfo.fire_level = 0;
    mShouldReset = true;
    mPos.set(0, 0, 0);
}

void ActorWorldInfo::releaseRayCast() {
    if (mRayCast) {
        mRayCast->release();
        mRayCast = nullptr;
    }
}

void ActorWorldInfo::calc() {
    if (mFlags.isOn(0x30))
        Manager::instance()->addActorWorldInfo(this);
    update();
}

const f32& ActorWorldInfo::getWindSpeed() const {
    return mWindSpeed;
}

}  // namespace ksys::world
