#include "KingSystem/Utils/MathUtil.h"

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

}  // namespace ksys::util
