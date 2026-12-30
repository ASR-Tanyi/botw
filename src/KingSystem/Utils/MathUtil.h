#pragma once

#include <cmath>
#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>

namespace ksys::util {

/// Remap `value` from a [low, high] range to [new_low, new_high].
inline float remapRange(float value, float low, float high, float new_low, float new_high) {
    return new_low + (value - low) * (new_high - new_low) / (high - low);
}

/// Wraps an angle to [0, 2π).
inline f32 wrapAngle(f32 angle) {
    angle -= sead::Mathf::floor(angle * (1.0f / sead::Mathf::pi2())) * sead::Mathf::pi2();
    if (angle >= sead::Mathf::pi2())
        angle = 0.0f;
    return angle;
}

/// Moves a position horizontally.
/// @param angle Yaw angle in radians
void moveByAngle(sead::Vector3f* pos, f32 angle, f32 distance);
/// Sets the X and Z components of a vector.
/// @param angle Yaw angle in radians
void setHorizontalDir(sead::Vector3f* vec, f32 angle, f32 length);

// These rotate a vector around an axis. All angles are in radians.
void rotateX(sead::Vector3f* vec, f32 angle);
void rotateY(sead::Vector3f* vec, f32 angle);
void rotateZ(sead::Vector3f* vec, f32 angle);

/// Wraps an angle to [-π, π].
f32 normalizeAngle(f32 angle);

bool isNanOrInf(const f32& value);
bool isNanOrInf(const sead::Vector2f& value);
bool isNanOrInf(const sead::Vector3f& value);

/// Clamp `value` to [low, high] and then remap the value to the range [new_low, new_high].
inline float clampAndRemapRange(float value, float low, float high, float new_low, float new_high) {
    value = sead::Mathf::clamp(value, low, high);
    return remapRange(value, low, high, new_low, new_high);
}

/// Moves a position horizontally.
/// @param angle Yaw angle, as an index
void moveByAngleMaybe(sead::Vector3f* pos, const u32& angle, f32 distance);

// too specific for sead
inline float sqXZDistance(const sead::Vector3f& a, const sead::Vector3f& b) {
    return sead::Mathf::square(a.x - b.x) + sead::Mathf::square(a.z - b.z);
}

inline float dot(sead::Vector3f u, const sead::Matrix34f& mtx, int row) {
    return u.x * mtx(row, 0) + u.y * mtx(row, 1) + u.z * mtx(row, 2);
}

inline void lerp(sead::Vector3f* result, const sead::Vector3f& a, const sead::Vector3f& b,
                 float t) {
    result->x = a.x + (b.x - a.x) * t;
    result->y = a.y + (b.y - a.y) * t;
    result->z = a.z + (b.z - a.z) * t;
}

inline sead::Vector3f lerp(const sead::Vector3f& a, const sead::Vector3f& b, float t) {
    sead::Vector3f result;
    lerp(&result, a, b, t);
    return result;
}

inline bool isVectorInvalid(const sead::Vector3f& vec) {
    for (int i = 0; i < 3; ++i) {
        if (std::isnan(vec.e[i]))
            return true;
    }
    return false;
}

inline bool isMatrixInvalid(const sead::Matrix34f& matrix) {
    for (float x : matrix.a) {
        if (std::isnan(x))
            return true;
    }
    return false;
}

inline sead::Vector3f getCol(const sead::Matrix34f& mtx, int col) {
    sead::Vector3f result;
    mtx.getBase(result, col);
    return result;
}

/// Projects a vector onto the plane that is defined by a (normalized) normal vector.
void projectOnPlane(sead::Vector3f* out, const sead::Vector3f& vec, const sead::Vector3f& normal);
/// Projects a vector onto a (normalized) direction vector.
void projectOnDir(sead::Vector3f* out, const sead::Vector3f& vec, const sead::Vector3f& dir);
/// Returns the absolute value of the dot product.
/// @param x Whether the front direction has priority over the up direction (?)
void makeMtxFromFrontAndUpMaybe(sead::Matrix34f* mtx, const sead::Vector3f& front,
                                const sead::Vector3f& up, const sead::Vector3f& translation,
                                bool x);
/// The front direction always has priority over the up direction.
/// @param x Unused
// 0x00000071011f0260
void makeMtxFromFrontAndUp(sead::Matrix34f* mtx, const sead::Vector3f& front,
                           const sead::Vector3f& up, const sead::Vector3f& translation, bool x);

/// Calculates the axis and the angle of the rotation from one direction to another.
/// @param default_axis Used when the directions are parallel.
void calcRotationAxisAndAngle(sead::Vector3f* axis, f32* angle, const sead::Vector3f& from,
                              const sead::Vector3f& to, const sead::Vector3f& default_axis);

f32 absDot(const sead::Vector3f& a, const sead::Vector3f& b);
/// Returns the length of a vector after projecting it onto a plane. See projectOnPlane.
f32 calcLengthOnPlane(const sead::Vector3f& vec, const sead::Vector3f& normal);

}  // namespace ksys::util
