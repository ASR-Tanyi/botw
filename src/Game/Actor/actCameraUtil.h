#pragma once

#include <basis/seadTypes.h>

namespace uking::act {

/// Computes a horizontal field of view.
/// @param fovy Vertical field of view, in radians
/// @param aspect Aspect ratio (width / height)
f32 calcFovxFromFovy(f32 fovy, f32 aspect);

}  // namespace uking::act
