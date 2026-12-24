#pragma once

#include <math/seadVector.h>

namespace ksys::cam {

// These use the current look-at camera and return a default value if there is none.

/// @return false if there is no camera (`dir` is then set to zero)
// 0x0000007100d8c7fc
bool getCameraFrontDir(sead::Vector3f* dir);

/// @return the vertical field of view, in radians.
// 0x0000007100d8c888
f32 getCameraFovy();

// 0x0000007100d8c8fc
f32 getCameraAspect();

}  // namespace ksys::cam
