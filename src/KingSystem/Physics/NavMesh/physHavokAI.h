#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <limits>
#include <math/seadVector.h>
#include "KingSystem/Physics/NavMesh/physNavMeshFace.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

/// 3.5
extern const f32 cNavMeshDefaultMaxDistance;

class NavMeshCharacter;

struct NavMeshLineOfSightQuery {
    /// The current position of the character is used if this is NaN.
    sead::Vector3f start{std::numeric_limits<f32>::quiet_NaN(),
                         std::numeric_limits<f32>::quiet_NaN(),
                         std::numeric_limits<f32>::quiet_NaN()};
    /// The radius of the character is used if this is negative.
    f32 radius = -1.0f;
    /// Only used if the distance is negative.
    sead::Vector3f goal = sead::Vector3f::zero;
    sead::Vector3f dir = sead::Vector3f::ex;
    f32 distance = -1.0f;
    /// Maximum distance between the start position and the nav mesh.
    f32 max_start_distance = cNavMeshDefaultMaxDistance;
    s8 _30 = -1;
};
KSYS_CHECK_SIZE_NX150(NavMeshLineOfSightQuery, 0x34);

/// Positions that are not known are NaN.
struct NavMeshLineOfSightResult {
    sead::Vector3f hit_pos{std::numeric_limits<f32>::quiet_NaN(),
                           std::numeric_limits<f32>::quiet_NaN(),
                           std::numeric_limits<f32>::quiet_NaN()};
    sead::Vector3f end_pos{std::numeric_limits<f32>::quiet_NaN(),
                           std::numeric_limits<f32>::quiet_NaN(),
                           std::numeric_limits<f32>::quiet_NaN()};
    sead::Vector3f _18{std::numeric_limits<f32>::quiet_NaN(), std::numeric_limits<f32>::quiet_NaN(),
                       std::numeric_limits<f32>::quiet_NaN()};
    /// The start position on the nav mesh.
    sead::Vector3f start_pos{std::numeric_limits<f32>::quiet_NaN(),
                             std::numeric_limits<f32>::quiet_NaN(),
                             std::numeric_limits<f32>::quiet_NaN()};
    bool is_end_reached = false;
    bool _31 = false;
};
KSYS_CHECK_SIZE_NX150(NavMeshLineOfSightResult, 0x34);

/// Manages the nav meshes and the characters that move on them.
// TODO: incomplete
class HavokAI {
    SEAD_SINGLETON_DISPOSER(HavokAI)
    HavokAI();
    virtual ~HavokAI();

public:
    // 0x0000007100f82bcc
    void addCharacter(NavMeshCharacter* character);
    /// Finds the position on the nav mesh that is the closest to the specified position.
    /// @param closest_pos Optional.
    // 0x0000007100f87ed0
    NavMeshFace findClosestPos(sead::Vector3f* closest_pos, const sead::Vector3f& pos,
                               f32 max_distance);
    // 0x0000007100f88b1c
    NavMeshFace findClosestPosForCharacter(NavMeshCharacter* character, sead::Vector3f* closest_pos,
                                           const sead::Vector3f& pos, f32 max_distance);
    // 0x0000007100f88fd0
    NavMeshFace sub_7100F88FD0(NavMeshCharacter* character, sead::Vector3f* closest_pos,
                               const sead::Vector3f& pos, f32 max_distance);
    // 0x0000007100f87594
    bool sub_7100F87594(NavMeshCharacter* character, const sead::Vector3f* pos, f32 radius,
                        f32 distance, bool a5, sead::Vector3f* out);
    /// Finds the first position on the nav mesh between two positions.
    // 0x0000007100f87a80
    NavMeshFace castRay(sead::Vector3f* hit_pos, const sead::Vector3f& from,
                        const sead::Vector3f& to);
    /// @return true if the end can be reached.
    // 0x0000007100f86324
    bool checkLineOfSight(NavMeshCharacter* character, const NavMeshLineOfSightQuery& query,
                          NavMeshLineOfSightResult* result);
    // 0x0000007100f86334
    bool checkLineOfSight(NavMeshCharacter* character, const NavMeshLineOfSightQuery* queries_begin,
                          const NavMeshLineOfSightQuery* queries_end,
                          NavMeshLineOfSightResult* results);
    // 0x0000007100f842a8
    void checkLinesOfSight(NavMeshCharacter* character, const void* a2, void* a3,
                           const NavMeshLineOfSightQuery* queries, size_t num_queries,
                           NavMeshLineOfSightResult* results, void* a7);
    /// Does not take a character into account.
    // 0x0000007100f86174
    bool checkLineOfSight(const sead::Vector3f& start, const sead::Vector3f& end,
                          NavMeshLineOfSightResult* result, f32 max_height_difference);
    // 0x0000007100f83a94
    void destroyQuery(void* query);
    // 0x0000007100f83a9c
    void sub_7100F83A9C(void* query);
};

}  // namespace ksys::phys
