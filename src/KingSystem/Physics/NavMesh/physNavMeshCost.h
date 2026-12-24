#pragma once

#include <basis/seadTypes.h>
#include <prim/seadEnum.h>

namespace ksys::phys {

SEAD_ENUM(NavMeshCharacterType, Player, Horse, Enemy, Guardian, NPC, NPCGoron, NPCSwimmer,
          NPCGerudoPassable, Fish, Animal, SmallAnimal, DomesticAnimal, PoorSwimmer, GoodSwimmer,
          IceSwimmer, FireEnemy, WolfLink, GiantEnemy, GiantSwimmer, TallEnemy, Lynel)

/// Returns the cost of moving on a nav mesh face with the specified material.
/// The cost is infinite if characters of the specified type cannot use the material.
f32 getNavMeshCost(NavMeshCharacterType type, s32 material);

}  // namespace ksys::phys
