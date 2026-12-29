#include "KingSystem/Chemical/chmUtil.h"
#include <cmath>
#include <math/seadMathCalcCommon.h>

namespace ksys::chm {

static f32 addMax(f32 a, f32 b) {
    const f32 sign = a >= 0.0f ? 1.0f : -1.0f;
    if (sign == (b >= 0.0f ? 1.0f : -1.0f))
        return sign * sead::Mathf::max(sead::Mathf::abs(a), sead::Mathf::abs(b));
    return a + b;
}

// NON_MATCHING: regalloc
void addMaxVector(sead::Vector3f* out, const sead::Vector3f& value) {
    out->x = addMax(out->x, value.x);
    out->y = addMax(out->y, value.y);
    out->z = addMax(out->z, value.z);
}

f32 getSiValue(f32 value) {
    f32 exponent = std::log10(value);

    if (exponent > 24.0f)
        exponent -= 24.0f;
    else if (exponent > 21.0f)
        exponent -= 21.0f;
    else if (exponent > 18.0f)
        exponent -= 18.0f;
    else if (exponent > 15.0f)
        exponent -= 15.0f;
    else if (exponent > 12.0f)
        exponent -= 12.0f;
    else if (exponent > 9.0f)
        exponent -= 9.0f;
    else if (exponent > 6.0f)
        exponent -= 6.0f;
    else if (exponent > 3.0f)
        exponent -= 3.0f;
    else if (exponent > 0.0f)
        exponent -= 0.0f;
    else if (exponent > -3.0f)
        exponent += 3.0f;
    else if (exponent > -6.0f)
        exponent += 6.0f;
    else if (exponent > -9.0f)
        exponent += 9.0f;
    else if (exponent > -12.0f)
        exponent += 12.0f;
    else if (exponent > -15.0f)
        exponent += 15.0f;
    else if (exponent > -18.0f)
        exponent += 18.0f;
    else if (exponent > -21.0f)
        exponent += 21.0f;
    else if (exponent > -24.0f)
        exponent += 24.0f;

    return std::pow(10.0f, exponent);
}

const char* getSiPrefix(f32 value) {
    const f32 exponent = std::log10(value);

    if (exponent > 24.0f)
        return "Y";
    if (exponent > 21.0f)
        return "Z";
    if (exponent > 18.0f)
        return "E";
    if (exponent > 15.0f)
        return "P";
    if (exponent > 12.0f)
        return "T";
    if (exponent > 9.0f)
        return "G";
    if (exponent > 6.0f)
        return "M";
    if (exponent > 3.0f)
        return "k";
    if (exponent > 0.0f)
        return " ";
    if (exponent > -3.0f)
        return "m";
    if (exponent > -6.0f)
        return "u";
    if (exponent > -9.0f)
        return "n";
    if (exponent > -12.0f)
        return "p";
    if (exponent > -15.0f)
        return "f";
    if (exponent > -18.0f)
        return "a";
    if (exponent > -21.0f)
        return "z";
    if (exponent > -24.0f)
        return "y";
    return "_";
}

}  // namespace ksys::chm
