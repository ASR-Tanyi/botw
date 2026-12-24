#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "Game/Actor/Camera/actCameraParams.h"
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

// 0x000000710092db0c
void acquireCameraActor_0(ksys::act::BaseProcAccessor* accessor);

// 0x0000007100924be4
void acquirePlayerActor_0(ksys::act::BaseProcAccessor* accessor);
// 0x0000007100926a50
void acquirePlayerActor(ksys::act::BaseProcAccessor* accessor);

// 0x0000007100924f08
void getCameraStickInput(sead::Vector2f* stick);
inline bool isCameraStickActive() {
    sead::Vector2f stick = sead::Vector2f::zero;
    getCameraStickInput(&stick);
    return stick.x != 0.0f || stick.y != 0.0f;
}
// 0x0000007100927110
bool isCameraPadButton13TriggeredMaybe();
// 0x00000071009271b0
bool isCameraPadButton13HeldMaybe();

/// Wraps an angle to [-180, 180).
f32 normalizeAngleDeg(f32 angle);
/// @return the normalized opposite of an angle
f32 getOppositeAngleDeg(const f32& angle);
void flipAngleDeg(f32* angle);
f32 calcAbsFloat(const f32& value);
f32 calcCosDeg(const f32& angle);
/// Wraps an angle to [-180, 180]. This is only suitable for angles that are not far out of range.
f32 normalizeAngleDegLoop(f32 angle);

void sortMinMax(f32* min, f32* max, f32 a, f32 b);
f32 clampLatitudeDeg(f32 lat);
void clampLatitudeRangeDeg(f32* min, f32* max, f32 a, f32 b);
f32 clampMinDistanceMaybe(f32 distance);
f32 clampFovyRad(f32 fovy);
f32 clamp01(f32 value);
void clamp01MinMax(f32* min, f32* max, f32 a, f32 b);

/// Computes a vector that is perpendicular to `dir` and to the Y axis.
/// @return false if `dir` is vertical
bool calcHorizontalPerpendicularScaledMaybe(const sead::Vector3f& dir, const f32& length,
                                            sead::Vector3f* out);

/// Adjusts a rate so that the result does not depend on the frame rate.
f32 calcTimeScaledRate(f32 delta_time, f32 rate);
/// @return whether an axis is inclined by less than 60 degrees
bool isMtx33AxisTiltBelow60Deg(const sead::Matrix33f& mtx, u32 axis);

s32 factorial(s32 n);

bool isValidCameraSavePointIdxMaybe(s32 idx);

struct CameraState {
    CameraState();

    void set(const sead::Vector3f& pos_, const sead::Vector3f& at_, const sead::Vector3f& up_,
             f32 fovy_, f32 twist_, f32 aspect_, f32 near_, f32 far_);

    f32 calcNearPlaneRadius(f32 margin) const;
    void calcNearPlaneCenter(sead::Vector3f* center) const;
    void sub_7100921B48(const sead::Vector3f& target);
    f32 calcPitchDeg() const;
    f32 calcYawDeg() const;
    f32 getTwistDeg() const;

    sead::Vector3f pos = sead::Vector3f::zero;
    sead::Vector3f at = sead::Vector3f::ez;
    sead::Vector3f up = sead::Vector3f::ey;
    f32 fovy = 1.5f;
    f32 twist = 0.0f;
    f32 aspect = 1.7f;
    f32 near = 1.0f;
    f32 far = 100.0f;
};

void updateCameraUpFromTwist(CameraState* state);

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
    PolarCoord(f32 radius_, f32 lat_, f32 lng_);
    explicit PolarCoord(const sead::Vector3f& vec);
    ~PolarCoord() {}

    PolarCoord& set(f32 radius_, f32 lat_, f32 lng_);
    PolarCoord& set(const sead::Vector3f& vec);
    /// Ensures that the radius and the latitude are in range.
    // 0x0000007100922b1c
    PolarCoord* normalize();
    sead::Vector3f calcVector() const;
    f32 setRadius(f32 radius_);
    PolarCoord calcOpposite() const;

    f32 radius;
    f32 lat;
    f32 lng;
};

/// A cubic Bézier curve that starts at a value and ends at another value.
class RationalCubicBezier {
public:
    RationalCubicBezier();
    virtual ~RationalCubicBezier() {}
    virtual f32 evaluate(f32 t) const;

    void setControlPointsAndWeights(f32 p0, f32 p1, f32 p2, f32 p3, f32 w1, f32 w2);

private:
    f32 mPoints[4]{};
    f32 mWeights[2]{};
};

class SineEaseTimer {
public:
    SineEaseTimer();
    virtual ~SineEaseTimer() {}

    void init(f32 duration, f32 progress);
    void setDurationScale(f32 scale);
    void update();
    void setProgress(f32 progress);

    f32 mDuration;
    f32 mDurationScaleMaybe;
    f32 mSpeed;
    f32 mProgress;
    f32 mValue;
};

}  // namespace uking::act
