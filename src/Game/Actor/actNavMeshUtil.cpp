#include "Game/Actor/actNavMeshUtil.h"
#include <algorithm>
#include <cmath>
#include <container/seadSafeArray.h>
#include <limits>
#include <math/seadMathCalcCommon.h>
#include "KingSystem/Physics/NavMesh/physHavokAI.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCost.h"

namespace uking::act {

bool findTraversableNavMeshPos(sead::Vector3f* closest_pos, ksys::phys::NavMeshCharacter* character,
                               const sead::Vector3f& pos, f32 max_distance) {
    const auto face =
        ksys::phys::HavokAI::instance()->findClosestPos(closest_pos, pos, max_distance);
    return face.isValid() && character->canTraverse(face.getMaterial());
}

bool hasNavMeshBelowPos(const sead::Vector3f& pos, f32 max_height) {
    sead::Vector3f from = pos;
    from.y += 2.0f;
    sead::Vector3f to = from;
    to -= sead::Vector3f::ey * (max_height + 2.0f);

    auto* havok_ai = ksys::phys::HavokAI::instance();
    if (!havok_ai)
        return false;

    sead::Vector3f ground_pos;
    const auto face = havok_ai->castRay(&ground_pos, from, to);
    if (!face.isValid() || !ksys::phys::isNavMeshMaterialTraversable(
                               ksys::phys::NavMeshCharacterType::WolfLink, face.getMaterial())) {
        return false;
    }
    if (pos.y > ground_pos.y)
        return pos.y - ground_pos.y <= max_height;
    return true;
}

bool findNavMeshPosBelow(sead::Vector3f* ground_pos, const sead::Vector3f& pos,
                         ksys::phys::NavMeshCharacterType type, f32 max_height) {
    sead::Vector3f to = sead::Vector3f::ey;
    to *= max_height;
    to.setSub(pos, to);

    auto* havok_ai = ksys::phys::HavokAI::instance();
    if (!havok_ai) {
        ground_pos->set(sead::Vector3f::zero);
        return false;
    }

    const auto face = havok_ai->castRay(ground_pos, pos, to);
    return face.isValid() && ksys::phys::isNavMeshMaterialTraversable(type, face.getMaterial());
}

static bool checkLineOfSight(sead::Vector3f* end_pos, ksys::phys::NavMeshCharacter* character,
                             ksys::phys::NavMeshLineOfSightQuery& query, f32 max_start_distance) {
    ksys::phys::NavMeshLineOfSightResult result;
    query.max_start_distance = max_start_distance;
    query.radius = 0.1f;
    const bool reached = character->checkLineOfSight(query, &result);
    if (end_pos)
        end_pos->set(result._18);
    return reached;
}

bool checkNavMeshLineOfSight(sead::Vector3f* end_pos, ksys::phys::NavMeshCharacter* character,
                             const sead::Vector3f& goal, f32 max_start_distance) {
    ksys::phys::NavMeshLineOfSightQuery query;
    query.goal = goal;
    return checkLineOfSight(end_pos, character, query, max_start_distance);
}

bool checkNavMeshLineOfSightAlongDir(sead::Vector3f* end_pos,
                                     ksys::phys::NavMeshCharacter* character,
                                     const sead::Vector3f& dir, f32 distance,
                                     f32 max_start_distance) {
    ksys::phys::NavMeshLineOfSightQuery query;
    query.dir = dir;
    query.distance = distance;
    return checkLineOfSight(end_pos, character, query, max_start_distance);
}

void findReachableNavMeshPos(sead::Vector3f* pos, ksys::phys::NavMeshCharacter* character,
                             const sead::Vector3f& dir, s32 num_dirs, f32 distance,
                             f32 max_start_distance) {
    findReachableNavMeshPos(pos, character, dir, dir, num_dirs, distance, max_start_distance);
}

// NON_MATCHING: Clang duplicates the call to checkLinesOfSight for num_dirs < 1
void findReachableNavMeshPos(sead::Vector3f* pos, ksys::phys::NavMeshCharacter* character,
                             const sead::Vector3f& from_dir, const sead::Vector3f& to_dir,
                             s32 num_dirs, f32 distance, f32 max_start_distance) {
    const f32 dot = from_dir.dot(to_dir);
    sead::Vector3f cross;
    cross.setCross(from_dir, to_dir);
    f32 angle = std::atan2(cross.length(), dot);
    s32 num_steps = num_dirs;
    if (angle <= sead::Mathf::epsilon())
        angle = sead::Mathf::pi2();
    else
        --num_steps;

    sead::Matrix33f mtx;
    mtx.makeR({0, angle / num_steps, 0});

    sead::Vector3f dir = from_dir;
    sead::SafeArray<ksys::phys::NavMeshLineOfSightQuery, 32> queries;
    sead::SafeArray<ksys::phys::NavMeshLineOfSightResult, 32> results;
    for (s32 i = 0; i < num_dirs; ++i) {
        queries[i].dir = dir;
        queries[i].distance = distance;
        queries[i].max_start_distance = max_start_distance;
        dir.mul(mtx);
    }
    character->checkLinesOfSight(queries.mBuffer, std::min<size_t>(u32(num_dirs), queries.size()),
                                 results.mBuffer);

    s32 best_idx = 0;
    bool found = false;
    f32 min_distance = std::numeric_limits<f32>::max();
    f32 max_distance = -1.0f;
    for (s32 i = 0; i < num_dirs; ++i) {
        const auto& result = results[i];
        const f32 end_x = result._18.x;
        const f32 end_z = result._18.z;
        bool is_best;
        if (result.is_end_reached) {
            const f32 dx = end_x - character->getGoal().x;
            const f32 dz = end_z - character->getGoal().z;
            const f32 sq_distance = dx * dx + dz * dz;
            is_best = sq_distance < min_distance;
            is_best |= !found;
            found = true;
            if (is_best)
                min_distance = sq_distance;
        } else {
            const f32 dx = result.hit_pos.x - end_x;
            const f32 dz = result.hit_pos.z - end_z;
            const f32 sq_distance = dx * dx + dz * dz;
            is_best = sq_distance > max_distance;
            is_best &= !found;
            if (is_best)
                max_distance = sq_distance;
        }
        if (is_best)
            best_idx = i;
    }
    pos->set(results[best_idx]._18);
}

// NON_MATCHING: the rows of the matrix are multiplied in a different order
void calcEllipsoidPoint(sead::Vector3f* point, const sead::Matrix34f& mtx,
                        const sead::BoundBox3f& box, const sead::Vector3f& pos) {
    sead::Matrix34f inverse_mtx;
    inverse_mtx.setInverse(mtx);
    sead::Vector3f dir;
    dir.setMul(inverse_mtx, pos);
    dir.normalize();
    if (!point)
        return;

    dir = {dir.x * box.getHalfSizeX(), dir.y * box.getHalfSizeY(), dir.z * box.getHalfSizeZ()};
    dir.mul(mtx);
    *point = dir;
}

}  // namespace uking::act
