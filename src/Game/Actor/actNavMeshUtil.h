#pragma once

#include <basis/seadTypes.h>
#include <math/seadBoundBox.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>

namespace ksys::phys {
class NavMeshCharacter;
class NavMeshCharacterType;
}  // namespace ksys::phys

namespace uking::act {

/// Checks whether there is a face that the character can traverse close to a position.
/// @param closest_pos [out] Optional.
bool findTraversableNavMeshPos(sead::Vector3f* closest_pos, ksys::phys::NavMeshCharacter* character,
                               const sead::Vector3f& pos, f32 max_distance);
bool hasNavMeshBelowPos(const sead::Vector3f& pos, f32 max_height);
/// @param ground_pos [out] Position on the nav mesh.
bool findNavMeshPosBelow(sead::Vector3f* ground_pos, const sead::Vector3f& pos,
                         ksys::phys::NavMeshCharacterType type, f32 max_height);

/// @param end_pos [out] Optional. The last position that can be reached.
/// @param max_start_distance Maximum distance between the character and the nav mesh
bool checkNavMeshLineOfSight(sead::Vector3f* end_pos, ksys::phys::NavMeshCharacter* character,
                             const sead::Vector3f& goal, f32 max_start_distance);
bool checkNavMeshLineOfSightAlongDir(sead::Vector3f* end_pos,
                                     ksys::phys::NavMeshCharacter* character,
                                     const sead::Vector3f& dir, f32 distance,
                                     f32 max_start_distance);

/// Checks several directions between two directions and finds the best position.
/// @param num_dirs At most 32.
void findReachableNavMeshPos(sead::Vector3f* pos, ksys::phys::NavMeshCharacter* character,
                             const sead::Vector3f& dir, s32 num_dirs, f32 distance,
                             f32 max_start_distance);
void findReachableNavMeshPos(sead::Vector3f* pos, ksys::phys::NavMeshCharacter* character,
                             const sead::Vector3f& from_dir, const sead::Vector3f& to_dir,
                             s32 num_dirs, f32 distance, f32 max_start_distance);

/// Calculates the point on the ellipsoid inside a bounding box that is in the direction of a
/// position.
/// @param point [out] Optional.
void calcEllipsoidPoint(sead::Vector3f* point, const sead::Matrix34f& mtx,
                        const sead::BoundBox3f& box, const sead::Vector3f& pos);

}  // namespace uking::act
