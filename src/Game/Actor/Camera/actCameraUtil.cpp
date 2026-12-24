#include "Game/Actor/Camera/actCameraUtil.h"
#include <cmath>
#include <math/seadMathCalcCommon.h>

namespace uking::act {

namespace {

/// Rounds a value away from zero.
f32 roundUpToMultiple(f32 value, s32 multiple) {
    const s32 integer = value;
    const s32 remainder = integer % multiple;
    if (integer == value && remainder == 0)
        return integer;
    return integer - remainder + (integer >= 0 ? multiple : -multiple);
}

/// Rounds a value towards zero.
f32 roundDownToMultiple(f32 value, s32 multiple) {
    const s32 integer = value;
    const s32 remainder = integer % multiple;
    if (integer == value && remainder == 0)
        return integer;
    return integer - remainder;
}

inline f32 normalizeAngleDegImpl(f32 angle) {
    if (angle < -180.0f)
        return angle + roundUpToMultiple(-180.0f - angle, 360);
    if (angle >= 180.0f)
        return angle - roundDownToMultiple(angle + 180.0f, 360);
    return angle;
}

}  // namespace

f32 normalizeAngleDeg(f32 angle) {
    return normalizeAngleDegImpl(angle);
}

f32 getOppositeAngleDeg(const f32& angle) {
    return normalizeAngleDegImpl(angle + 180.0f);
}

void flipAngleDeg(f32* angle) {
    *angle = normalizeAngleDegImpl(*angle + 180.0f);
}

f32 calcAbsFloat(const f32& value) {
    return value < 0.0f ? -value : value;
}

f32 calcCosDeg(const f32& angle) {
    return std::cos(sead::Mathf::deg2rad(angle));
}

PolarCoord::PolarCoord(f32 radius_, f32 lat_, f32 lng_) : lat(0.0f), lng(0.0f) {
    set(radius_, lat_, lng_);
}

PolarCoord& PolarCoord::set(f32 radius_, f32 lat_, f32 lng_) {
    radius = radius_;
    lat = normalizeAngleDegImpl(lat_);
    lng = normalizeAngleDegImpl(lng_);
    return *normalize();
}

PolarCoord::PolarCoord(const sead::Vector3f& vec) : lat(0.0f), lng(0.0f) {
    set(vec);
}

// NON_MATCHING: regalloc
PolarCoord& PolarCoord::set(const sead::Vector3f& vec) {
    const f32 x = vec.x;
    const f32 y = vec.y;
    const f32 z = vec.z;
    const f64 squared_y = y * y;
    const f64 squared_xz = f64(x * x) + f64(z * z);
    const f64 squared_length = squared_y + squared_xz;
    const f32 xz = squared_xz > 0.0 ? f32(std::sqrt(squared_xz)) : 0.0f;
    const f32 length = squared_length > 0.0 ? f32(std::sqrt(squared_length)) : 0.0f;
    radius = length;
    lat = normalizeAngleDegImpl(sead::Mathf::rad2deg(sead::Mathf::piHalf() - std::atan2(xz, y)));
    lng = normalizeAngleDegImpl(sead::Mathf::rad2deg(std::atan2(x, z)));
    return *normalize();
}

sead::Vector3f PolarCoord::calcVector() const {
    const f32 cos_lat = std::cos(sead::Mathf::deg2rad(lat));
    const f32 sin_lat = std::sin(sead::Mathf::deg2rad(lat));
    const f32 cos_lng = std::cos(sead::Mathf::deg2rad(lng));
    const f32 sin_lng = std::sin(sead::Mathf::deg2rad(lng));
    return {sin_lng * (cos_lat * radius), sin_lat * radius, cos_lng * (cos_lat * radius)};
}

f32 PolarCoord::setRadius(f32 radius_) {
    radius = radius_;
    return normalize()->radius;
}

PolarCoord PolarCoord::calcOpposite() const {
    return PolarCoord(radius, normalizeAngleDegImpl(-lat), normalizeAngleDegImpl(lng + 180.0f));
}

s32 factorial(s32 n) {
    if (n >= 3)
        return n * factorial(n - 1);
    return n > 0 ? n : n == 0 ? 1 : -1;
}

RationalCubicBezier::RationalCubicBezier() = default;

void RationalCubicBezier::setControlPointsAndWeights(f32 p0, f32 p1, f32 p2, f32 p3, f32 w1,
                                                     f32 w2) {
    mPoints[0] = p0;
    mPoints[1] = p1;
    mPoints[2] = p2;
    mPoints[3] = p3;
    mWeights[0] = sead::Mathf::max(0.0f, w1);
    mWeights[1] = sead::Mathf::max(0.0f, w2);
}

void sortMinMax(f32* min, f32* max, f32 a, f32 b) {
    *min = sead::Mathf::min(a, b);
    *max = sead::Mathf::max(a, b);
}

f32 clampLatitudeDeg(f32 lat) {
    return sead::Mathf::clamp(lat, -89.9f, 89.9f);
}

void clampLatitudeRangeDeg(f32* min, f32* max, f32 a, f32 b) {
    a = sead::Mathf::clamp(a, -89.9f, 89.9f);
    b = sead::Mathf::clamp(b, -89.9f, 89.9f);
    *min = sead::Mathf::min(a, b);
    *max = sead::Mathf::max(a, b);
}

f32 clampMinDistanceMaybe(f32 distance) {
    return sead::Mathf::max(0.01f, distance);
}

f32 clampFovyRad(f32 fovy) {
    return sead::Mathf::clamp(fovy, sead::Mathf::deg2rad(0.1f), sead::Mathf::deg2rad(179.9f));
}

f32 clamp01(f32 value) {
    return sead::Mathf::clamp(value, 0.0f, 1.0f);
}

void clamp01MinMax(f32* min, f32* max, f32 a, f32 b) {
    a = sead::Mathf::clamp(a, 0.0f, 1.0f);
    b = sead::Mathf::clamp(b, 0.0f, 1.0f);
    *min = sead::Mathf::min(a, b);
    *max = sead::Mathf::max(a, b);
}

f32 normalizeAngleDegLoop(f32 angle) {
    while (angle < -180.0f)
        angle += 360.0f;
    while (angle > 180.0f)
        angle -= 360.0f;
    return angle;
}

bool calcHorizontalPerpendicularScaledMaybe(const sead::Vector3f& dir, const f32& length,
                                            sead::Vector3f* out) {
    if (dir.x == 0.0f && dir.z == 0.0f)
        return false;
    sead::Vector3f horizontal_dir{dir.x, 0.0f, dir.z};
    horizontal_dir.normalize();
    out->x = horizontal_dir.z;
    out->y = 0.0f;
    out->z = -horizontal_dir.x;
    *out *= length;
    return true;
}

bool isMtx33AxisTiltBelow60Deg(const sead::Matrix33f& mtx, u32 axis) {
    if (axis > 2)
        return false;
    const sead::Vector3f base = mtx.getBase(axis);
    if (base.x == 0.0f && base.y == 0.0f && base.z == 0.0f)
        return false;
    const f32 horizontal_length = sead::Mathf::sqrt(base.x * base.x + base.z * base.z);
    if (horizontal_length == 0.0f)
        return false;
    return sead::Mathf::rad2deg(std::atan2(sead::Mathf::abs(base.y), horizontal_length)) < 60.0f;
}

f32 calcTimeScaledRate(f32 delta_time, f32 rate) {
    return 1.0f - std::pow(1.0f - rate, delta_time);
}

}  // namespace uking::act
