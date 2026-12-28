#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadSafeArray.h>
#include <gsys/gsysModelAccessKey.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include <prim/seadTypedBitFlag.h>
#include "KingSystem/ActorSystem/Awareness/actAwarenessSensor.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class ActorLinkConstDataAccess;
class AwarenessFilter;
class AwarenessSensorParam;
enum class AwarenessSensorType : s32;

// FIXME
class AwarenessInstance {
public:
    enum class Flag : u8 {
        _2 = 2,
        _4 = 4,
        _8 = 8,
        /// Whether the eye position must not be updated.
        FixedEyePos = 0x10,
        _20 = 0x20,
        _40 = 0x40,
        _80 = 0x80,
    };

    struct InitArg {
        Actor* actor;
        s32 _8;
        s32 num_sight_sources_max;
        s32 num_hearing_sources_max;
        s32 num_terror_sources_max;
        s32 num_worry_sources_max;
        s32 num_sources_max;
    };

    struct ConfigArg {
        /// The names of the bones the sensors are attached to.
        const sead::SafeString* sight_bone;
        const sead::SafeString* hearing_bone;
        const sead::SafeString* terror_bone;
        const sead::SafeString* worry_bone;
        const sead::SafeString* sensor_filter;
        const sead::SafeString* terror_filter;
        const sead::SafeString* name;
        const sead::SafeString* eye_bone;
        sead::Vector3f eye_offset;
        f32 max_range;
        f32 _50;
        f32 sight_range;
        f32 sight_angle;
        f32 sight_far_top;
        f32 sight_far_bottom;
        f32 sight_near_top;
        f32 sight_near_bottom;
        f32 sub_sight_range;
        f32 sub_sight_angle;
        f32 sub_sight_far_top;
        f32 sub_sight_far_bottom;
        f32 sub_sight_near_top;
        f32 sub_sight_near_bottom;
        f32 _84;
        f32 sight_ray_length;
        f32 sight_far_angle_distance;
        f32 sight_far_angle;
        f32 hearing_range;
        f32 hearing_behind_angle_min;
        f32 hearing_behind_angle_max;
        f32 hearing_behind_ratio;
        f32 hearing_notice_ratio;
        f32 hearing_warn_ratio;
        f32 terror_range;
        f32 terror_angle;
        f32 worry_range;
        sead::SafeArray<s32, 4> delays;
        /// See updateEyeMtx.
        s32 front_axis;
        s32 up_axis;
        bool _d0;
        bool _d1;
        bool ignore_weather;
        bool use_sight_far_angle;
    };
    KSYS_CHECK_SIZE_NX150(ConfigArg, 0xd8);

    AwarenessInstance();
    virtual ~AwarenessInstance();

    bool init(const InitArg& arg, sead::Heap* heap);
    bool finalize();
    /// @return false if there is no actor.
    bool configure(const ConfigArg& arg);
    /// Called after the actor has been calculated.
    void postCalc();
    void sleep();
    bool startPreparingForPreDelete();
    bool setSightAngle(f32 angle);

    void calcForEvent();
    void calc();
    void calc2();

    bool enable();
    void disable();

    bool isEnabled() const;
    bool enableSensor(AwarenessSensorType type);
    void disableSensor(AwarenessSensorType type);
    bool setSensorParam(const AwarenessSensorParam& param, AwarenessSensorType type);

    // Used for scaling the range of the sensors.
    void setAllSensorScales(f32 scale);
    void setSensorScale(AwarenessSensorType type, f32 scale);
    f32 getSensorScale(AwarenessSensorType type) const;

    void removeFilter(AwarenessFilter* filter);

    s32 get300() const { return mHighestNoticeLevel; }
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
    /// A bone a sensor is attached to.
    struct SensorBone {
        sead::Matrix34f mtx = sead::Matrix34f::ident;
        gsys::BoneAccessKeyEx key;
        bool valid = false;
    };
    KSYS_CHECK_SIZE_NX150(SensorBone, 0x70);

    /// Refers to a source that has been detected by a sensor.
    struct SourceRef {
        s32 sensor = -1;
        s32 source = -1;
    };

    void configureSensors(const ConfigArg& arg);
    void configureBone(s32 idx, const sead::SafeString* name);
    void updateMaxRangeMaybe();
    void getBoneWorldMatrix(sead::Matrix34f* mtx, const gsys::BoneAccessKey& key) const;
    void updateEyePos();
    void updateSensorMtxs();
    void updateEyeMtx();
    /// Sorts the sources that are visible by their importance and their distance.
    void updateSourceRefs();
    void updateHighestNoticeLevel();
    const sead::Matrix34f& getSensorMtx(AwarenessSensorType type) const {
        const auto& bone = mSensorBones[s32(type)];
        if (bone.valid)
            return bone.mtx;
        return mEyeMtxMaybe;
    }
    bool acquireOwnActor(ActorLinkConstDataAccess* accessor);
    /// @return true if the actor cannot be accessed or if it is not drawn.
    bool isActorNoDraw();
    /// Checks whether the source belongs to the actor of this instance.
    bool isOwnSource(AwarenessSourceBase* source) const;
    void processSource(AwarenessSensorType type, const sead::Vector3f& pos, AwarenessSource* source,
                       const sead::Matrix34f& source_mtx, bool a5);

    /* 0x008 */ DetectedAwarenessSources mSources;
    /* 0x028 */ BaseProcLink mActorLink;
    /* 0x038 */ sead::SafeArray<SensorBone, 4> mSensorBones;
    /* 0x1f8 */ gsys::BoneAccessKeyEx mEyeBoneKey;
    /* 0x230 */ sead::Matrix34f mEyeMtxMaybe;
    /* 0x260 */ sead::SafeArray<AwarenessSensor*, 4> mSensors;
    /* 0x280 */ sead::Buffer<SourceRef> mSourceRefs;
    /* 0x290 */ sead::FixedSafeString<32> mName;
    /* 0x2c8 */ sead::Vector3f mEyePosMaybe{0, 0, 0};
    /* 0x2d4 */ sead::Vector3f mEyeOffset = sead::Vector3f::zero;
    /* 0x2e0 */ Actor* mActor = nullptr;
    /* 0x2e8 */ AwarenessFilter* mFirstFilter = nullptr;
    /* 0x2f0 */ f32 _2f0 = 5.0f;
    /* 0x2f4 */ f32 mMaxRangeLimit = 0.0f;
    /* 0x2f8 */ f32 mMaxRange = 0.0f;
    /* 0x2fc */ f32 mAngle = 0.0f;
    /// The highest notice level of all the detected sources and the sensor that has detected it.
    /* 0x300 */ u32 mHighestNoticeLevel = 0;
    /* 0x304 */ s32 mHighestNoticeLevelSensor = -1;
    /* 0x308 */ s32 mNumSourceRefs = 0;
    /* 0x30c */ s32 mFrontAxis = 0;
    /* 0x310 */ s32 mUpAxis = 6;
    /* 0x314 */ s32 mNumSourcesMax = 0;
    /* 0x318 */ sead::BitFlag32 mTerrorFlags;
    /* 0x31c */ sead::BitFlag32 mTerrorFlagsOriginal;
    /* 0x320 */ sead::BitFlag32 mSensorFlags;
    /* 0x324 */ sead::BitFlag32 mSensorFlagsOriginal;
    /* 0x328 */ sead::BitFlag32 _328;
    /* 0x32c */ sead::BitFlag32 _32c;
    /* 0x330 */ sead::BitFlag32 _330;
    /* 0x334 */ sead::TypedBitFlag<Flag> mFlags;
    /* 0x335 */ bool _335 = false;
    /* 0x336 */ bool _336 = false;
    /* 0x337 */ bool mIsRegistered = false;
    /* 0x338 */ bool _338 = false;
};
KSYS_CHECK_SIZE_NX150(AwarenessInstance, 0x340);

}  // namespace ksys::act
