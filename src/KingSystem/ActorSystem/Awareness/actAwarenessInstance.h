#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadTypedBitFlag.h>
#include "KingSystem/ActorSystem/Awareness/actAwarenessSensor.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class AwarenessFilter;
class AwarenessSensorParamMaybe;
enum class AwarenessSensorType : s32;

// FIXME
class AwarenessInstance {
public:
    enum class Flag : u8 {
        _8 = 8,
        _10 = 0x10,
        _80 = 0x80,
    };

    AwarenessInstance();
    virtual ~AwarenessInstance();

    void calcForEvent();
    void calc();
    void calc2();

    bool enable();
    void disable();

    bool isEnabled() const;
    bool enableSensor(AwarenessSensorType type);
    void disableSensor(AwarenessSensorType type);
    bool setSensorParam(const AwarenessSensorParamMaybe& param, AwarenessSensorType type);

    // Used for scaling the range of the sensors.
    void setAllSensorScales(f32 scale);
    void setSensorScale(AwarenessSensorType type, f32 scale);
    f32 getSensorScale(AwarenessSensorType type) const;

    void removeFilter(AwarenessFilter* filter);

    s32 get300() const { return _300; }
    AwarenessSensor* getSensor(AwarenessSensorType type) const { return mSensors[s32(type)]; }
    /// Finds the next source that has been detected by a sensor.
    DetectedAwarenessSource* findNext(AwarenessSensorType type, AwarenessFilter* filter) const {
        auto* sensor = getSensor(type);
        return sensor ? sensor->getSources().findNext(filter) : nullptr;
    }
    /// @return the sources that have been detected by any sensor.
    const DetectedAwarenessSources& getSources() const { return mSources; }
    DetectedAwarenessSource* getSource(s32 idx) const {
        return mSources.size() > idx ? mSources.get(idx) : nullptr;
    }

    bool checkFlag(Flag flag) const { return mFlags.isOn(flag); }
    void setFlag(Flag flag) { mFlags.set(flag); }
    void resetFlag(Flag flag) { mFlags.reset(flag); }

    const sead::Matrix34f& getEyeMtxMaybe() const { return mEyeMtxMaybe; }
    const sead::Vector3f& getEyePosMaybe() const { return mEyePosMaybe; }

private:
    void updateMaxRangeMaybe();

    /* 0x008 */ DetectedAwarenessSources mSources;
    /* 0x028 */ u8 _28[0x230 - 0x28];
    /* 0x230 */ sead::Matrix34f mEyeMtxMaybe;
    /* 0x260 */ sead::SafeArray<AwarenessSensor*, 4> mSensors;
    /* 0x280 */ u8 _280[0x2c8 - 0x280];
    /* 0x2c8 */ sead::Vector3f mEyePosMaybe;
    /* 0x2d4 */ u8 _2d4[0x2e8 - 0x2d4];
    /* 0x2e8 */ AwarenessFilter* mFirstFilter;
    /* 0x2f0 */ u8 _2f0[0x300 - 0x2f0];
    /* 0x300 */ s32 _300;
    /* 0x304 */ u8 _304[0x334 - 0x304];
    /* 0x334 */ sead::TypedBitFlag<Flag> mFlags;
    /* 0x335 */ bool _335;
    /* 0x336 */ bool _336;
    /* 0x337 */ bool mIsRegistered;
    /* 0x338 */ u32 _338;
};
KSYS_CHECK_SIZE_NX150(AwarenessInstance, 0x340);

}  // namespace ksys::act
