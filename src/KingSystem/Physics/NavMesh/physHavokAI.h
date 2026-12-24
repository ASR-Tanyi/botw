#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <math/seadVector.h>
#include "KingSystem/Physics/NavMesh/physNavMeshFace.h"

namespace ksys::phys {

class NavMeshCharacter;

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
    // 0x0000007100f83a94
    void destroyQuery(void* query);
    // 0x0000007100f83a9c
    void sub_7100F83A9C(void* query);
};

}  // namespace ksys::phys
