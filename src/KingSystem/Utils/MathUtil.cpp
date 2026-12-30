#include "KingSystem/Utils/MathUtil.h"
#include <cmath>

namespace ksys::util {

void projectOnPlane(sead::Vector3f* out, const sead::Vector3f& vec, const sead::Vector3f& normal) {
    *out = -(normal * vec.dot(normal) - vec);
}

void projectOnDir(sead::Vector3f* out, const sead::Vector3f& vec, const sead::Vector3f& dir) {
    const f32 dot = vec.dot(dir);
    *out = dir;
    *out *= dot;
}

f32 absDot(const sead::Vector3f& a, const sead::Vector3f& b) {
    return sead::Mathf::abs(a.dot(b));
}

f32 calcLengthOnPlane(const sead::Vector3f& vec, const sead::Vector3f& normal) {
    return (normal * vec.dot(normal) - vec).length();
}

void setHorizontalDir(sead::Vector3f* vec, f32 angle, f32 length) {
    vec->x = std::sin(angle) * length;
    vec->z = std::cos(angle) * length;
}

void moveByAngle(sead::Vector3f* pos, f32 angle, f32 distance) {
    pos->x += std::sin(angle) * distance;
    pos->z += std::cos(angle) * distance;
}

void rotateX(sead::Vector3f* vec, f32 angle) {
    const f32 cos = std::cos(angle);
    const f32 sin = std::sin(angle);
    const f32 y = vec->y;
    const f32 z = vec->z;
    vec->y = cos * y - sin * z;
    vec->z = sin * y + cos * z;
}

void rotateY(sead::Vector3f* vec, f32 angle) {
    const f32 cos = std::cos(angle);
    const f32 sin = std::sin(angle);
    const f32 x = vec->x;
    const f32 z = vec->z;
    vec->x = cos * x + sin * z;
    vec->z = -sin * x + cos * z;
}

void rotateZ(sead::Vector3f* vec, f32 angle) {
    const f32 cos = std::cos(angle);
    const f32 sin = std::sin(angle);
    const f32 x = vec->x;
    const f32 y = vec->y;
    vec->x = cos * x - sin * y;
    vec->y = sin * x + cos * y;
}

f32 normalizeAngle(f32 angle) {
    const f32 offset = angle > sead::Mathf::pi() ? sead::Mathf::pi() : -sead::Mathf::pi();
    return angle - s32((offset + angle) / sead::Mathf::pi2()) * sead::Mathf::pi2();
}

bool isNanOrInf(const f32& value) {
    return std::isnan(value) || sead::Mathf::abs(value) > sead::Mathf::maxNumber();
}

bool isNanOrInf(const sead::Vector2f& value) {
    sead::Vector2f v;
    v.set(value);
    if (std::isnan(v.x) || std::isnan(v.y))
        return true;
    return sead::Mathf::abs(v.x) > sead::Mathf::maxNumber() ||
           sead::Mathf::abs(v.y) > sead::Mathf::maxNumber();
}

bool isNanOrInf(const sead::Vector3f& value) {
    sead::Vector3f v;
    v = value;
    if (std::isnan(v.x) || std::isnan(v.y) || std::isnan(v.z))
        return true;
    return sead::Mathf::abs(v.x) > sead::Mathf::maxNumber() ||
           sead::Mathf::abs(v.y) > sead::Mathf::maxNumber() ||
           sead::Mathf::abs(v.z) > sead::Mathf::maxNumber();
}

}  // namespace ksys::util
