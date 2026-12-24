#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwareness.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessFilter.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSensor.h"

namespace ksys::act {

void AwarenessInstance::disable() {
    if (auto* awareness = Awareness::instance()) {
        awareness->mInstances.deregisterInstance(this);
        mIsRegistered = false;
    }

    for (s32 i = 0; i < mSensors.size(); ++i) {
        if (mSensors[i]) {
            mSensors[i]->clearSources();
            mSensors[i]->disable();
        }
    }
}

bool AwarenessInstance::setSensorParam(const AwarenessSensorParamMaybe& param,
                                       AwarenessSensorType type) {
    auto* sensor = mSensors[s32(type)];
    if (!sensor || !sensor->setParamMaybe(param))
        return false;
    updateMaxRangeMaybe();
    return true;
}

bool AwarenessInstance::enable() {
    if (!isEnabled()) {
        auto* awareness = Awareness::instance();
        if (!awareness || !awareness->mInstances.registerInstance(this))
            return false;
        mIsRegistered = true;
    }

    for (s32 i = 0; i < mSensors.size(); ++i) {
        if (mSensors[i])
            mSensors[i]->enable();
    }
    return true;
}

bool AwarenessInstance::isEnabled() const {
    for (s32 i = 0; i < mSensors.size(); ++i) {
        if (mSensors[i] && mSensors[i]->isEnabled())
            return true;
    }
    return mIsRegistered;
}

bool AwarenessInstance::enableSensor(AwarenessSensorType type) {
    if (!mSensors[s32(type)])
        return false;

    if (!isEnabled()) {
        auto* awareness = Awareness::instance();
        if (!awareness || !awareness->mInstances.registerInstance(this))
            return false;
        mIsRegistered = true;
    }

    mSensors[s32(type)]->enable();
    return true;
}

void AwarenessInstance::disableSensor(AwarenessSensorType type) {
    auto* sensor = mSensors[s32(type)];
    if (!sensor)
        return;

    sensor->clearSources();
    mSensors[s32(type)]->disable();

    if (!isEnabled()) {
        if (auto* awareness = Awareness::instance()) {
            awareness->mInstances.deregisterInstance(this);
            mIsRegistered = false;
        }
    }
}

void AwarenessInstance::setAllSensorScales(f32 scale) {
    for (s32 i = 0; i < mSensors.size(); ++i) {
        if (mSensors[i])
            mSensors[i]->setScale(scale);
    }
    updateMaxRangeMaybe();
}

void AwarenessInstance::setSensorScale(AwarenessSensorType type, f32 scale) {
    if (auto* sensor = mSensors[s32(type)])
        sensor->setScale(scale);
    updateMaxRangeMaybe();
}

// NON_MATCHING: the ends of both branches are merged in the original
void AwarenessInstance::removeFilter(AwarenessFilter* filter) {
    if (!mFirstFilter)
        return;

    if (mFirstFilter == filter) {
        mFirstFilter = filter->mNext;
        if (mFirstFilter)
            mFirstFilter->mPrev = nullptr;
        filter->mNext = nullptr;
        filter->mInstance = nullptr;
        filter->mPrev = nullptr;
        return;
    }

    AwarenessFilter* prev = nullptr;
    for (auto* it = mFirstFilter; it; it = it->mNext) {
        if (it == filter) {
            if (prev)
                prev->mNext = filter->mNext;
            if (filter->mNext)
                filter->mNext->mPrev = prev;
            filter->mNext = nullptr;
            filter->mInstance = nullptr;
            filter->mPrev = nullptr;
            return;
        }
        prev = it;
    }
}

f32 AwarenessInstance::getSensorScale(AwarenessSensorType type) const {
    auto* sensor = mSensors[s32(type)];
    return sensor ? sensor->getScale() : 0.0f;
}

}  // namespace ksys::act
