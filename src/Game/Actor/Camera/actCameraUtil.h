#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking {

class GyroAimOrientation {
public:
    GyroAimOrientation();

    void reset();
    void update();

private:
    sead::Matrix33f _0;
    sead::Matrix33f _24;
    sead::SafeArray<sead::Matrix33f, 3> _48;
    sead::Matrix33f _b4;
    bool _d8;
    bool _d9;
    bool _da;
};

}  // namespace uking

namespace uking::act {

f32 normalizeAngleDeg(f32 angle);

struct CameraState {
    CameraState();

    sead::Vector3f pos;
    sead::Vector3f at;
    sead::Vector3f up;
    f32 _24;
    f32 twist;
    f32 _2c;
    f32 _30;
    f32 _34;
};

struct CameraEventMultiTalkTargetMaybe {
    CameraEventMultiTalkTargetMaybe();

    s32 target_actor;
    sead::SafeString actor_name;
    sead::SafeString unique_name;
    sead::Matrix34f mtx;
    sead::Vector3f _58;
    sead::Vector3f _64;
    ksys::act::BaseProcLink link;
    s32 _80;
    s32 _84;
    s32 _88;
};

/// A direction and a distance. The angles are in degrees.
struct PolarCoord {
    PolarCoord() : radius(0.0f), lat(normalizeAngleDeg(0.0f)), lng(normalizeAngleDeg(0.0f)) {}

    f32 radius;
    f32 lat;
    f32 lng;
};

class SineEaseTimer {
public:
    SineEaseTimer();
    virtual ~SineEaseTimer() {}

    f32 mDuration;
    f32 mDurationScaleMaybe;
    f32 mSpeed;
    f32 mProgress;
    f32 mValue;
};

}  // namespace uking::act
