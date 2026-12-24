#pragma once

#include <math/seadVector.h>

namespace ksys::cam {

// These use the current look-at camera and return a default value if there is none.

/// Checks whether a position is visible to the camera (ignoring any obstacles).
/// @param margin Size of the margin around the screen, relative to the screen size
/// @return false if there is no camera
// 0x0000007100d8c538
bool isPosInCameraView(const sead::Vector3f& pos, f32 margin, f32 max_distance);

/// Checks whether a sphere is visible to the camera (ignoring any obstacles).
// 0x0000007100d8c594
bool isSphereInCameraFrustum(const sead::Vector3f& pos, f32 radius);

/// @return false if there is no camera (`dir` is then set to zero)
// 0x0000007100d8c7fc
bool getCameraFrontDir(sead::Vector3f* dir);

/// @return the vertical field of view, in radians.
// 0x0000007100d8c888
f32 getCameraFovy();

// 0x0000007100d8c8fc
f32 getCameraAspect();

}  // namespace ksys::cam
