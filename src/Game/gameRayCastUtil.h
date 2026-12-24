#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>

namespace ksys::phys {
class MaterialMask;
}

namespace uking {

/// Checks whether the ground in a direction is lower than `height`, or whether it is a slope
/// that is too steep.
bool checkGroundStep(const sead::Vector3f& pos, const sead::Vector3f& dir, f32 distance,
                     f32 height);

/// All output parameters are optional.
/// @return true if something was hit.
bool rayCastGround(const sead::Vector3f& from, const sead::Vector3f& to, sead::Vector3f* hit_pos,
                   sead::Vector3f* hit_normal, ksys::phys::MaterialMask* hit_material);

}  // namespace uking
