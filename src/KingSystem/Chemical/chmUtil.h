#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>

namespace ksys::act {
class Chemical;
}

namespace ksys::chm {

/// Adds a vector to another one. For components that have the same sign, the maximum is used.
void addMaxVector(sead::Vector3f* out, const sead::Vector3f& value);

// 0x0000007100d998b4
bool sub_7100D998B4(const act::Chemical* source, const act::Chemical* object);

/// Scales a value so that it can be printed with a SI prefix.
f32 getSiValue(f32 value);
/// @return the SI prefix (k, M, m, u...) that should be used to print the value.
const char* getSiPrefix(f32 value);

}  // namespace ksys::chm
