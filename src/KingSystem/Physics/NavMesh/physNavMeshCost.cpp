#include "KingSystem/Physics/NavMesh/physNavMeshCost.h"
#include <limits>

namespace ksys::phys {

constexpr s32 cNumCostTableMaterials = 15;
constexpr f32 cInf = std::numeric_limits<f32>::infinity();

// clang-format off
static const f32 sNavMeshCosts[NavMeshCharacterType::size()][cNumCostTableMaterials] = {
    // Player
    {1, 1, 2, 1, 1, 1, cInf, cInf, cInf, 1, 1, 1, 1, cInf, 1},
    // Horse
    {1, 1, cInf, cInf, 1, 1, cInf, cInf, cInf, cInf, 1, 1, 1, cInf, 1},
    // Enemy
    {1, 1, 2, cInf, 1, 1, cInf, cInf, cInf, cInf, 1, 1, 1, cInf, 1},
    // Guardian
    {1, 1, cInf, cInf, 1, 1, cInf, cInf, cInf, cInf, 1, 1, 1, cInf, 1},
    // NPC
    {1, 0.06, cInf, 1, 1, 1, cInf, cInf, cInf, 0.06, 1, 1, 1, cInf, cInf},
    // NPCGoron
    {1, 0.06, cInf, 1, 1, 1, cInf, cInf, 1, 0.06, 1, 1, 1, cInf, cInf},
    // NPCSwimmer
    {1, 0.06, cInf, 1, 1, 1, 0.5, cInf, 0.5, 0.06, 1, 1, 1, 0.5, cInf},
    // NPCGerudoPassable
    {1, 0.06, cInf, 1, 1, 1, cInf, cInf, cInf, 0.06, 1, 1, 1, cInf, 1},
    // Fish
    {cInf, cInf, cInf, cInf, cInf, cInf, 1, cInf, cInf, cInf, cInf, cInf, cInf, 1, cInf},
    // Animal
    {1, 1, cInf, cInf, 1, 1, cInf, cInf, cInf, cInf, 1, 1, 1, cInf, 1},
    // SmallAnimal
    {1, 1, 2, cInf, 1, 1, cInf, cInf, cInf, cInf, 1, 1, 1, cInf, 1},
    // DomesticAnimal
    {1, 1, cInf, 1, 1, 1, cInf, cInf, cInf, 1, 1, 1, 1, cInf, 1},
    // PoorSwimmer
    {1, 1, 2, cInf, 1, 1, 2, cInf, 2, cInf, 1, 1, 1, 2, 1},
    // GoodSwimmer
    {1, 1, 2, cInf, 1, 1, 0.5, cInf, 0.5, cInf, 1, 1, 1, 0.5, 1},
    // IceSwimmer
    {1, 1, 2, cInf, 1, 1, 0.5, cInf, cInf, cInf, 1, 1, 1, 0.5, 1},
    // FireEnemy
    {1, 1, 2, cInf, 1, 1, cInf, cInf, cInf, cInf, 1, 1, 1, cInf, 1},
    // WolfLink
    {1, 1, 2, cInf, 1, 1, cInf, cInf, cInf, cInf, 1, 1, 1, cInf, 1},
    // GiantEnemy
    {1, 1, 2, cInf, 1, cInf, cInf, cInf, cInf, cInf, cInf, 1, 1, cInf, 1},
    // GiantSwimmer
    {1, 1, 2, cInf, 1, cInf, 2, cInf, 2, cInf, cInf, 1, 1, cInf, 1},
    // TallEnemy
    {1, 1, 2, cInf, 1, cInf, cInf, cInf, cInf, cInf, 1, 1, 1, cInf, 1},
    // Lynel
    {1, 1, 2, cInf, 1, 1, cInf, cInf, cInf, cInf, 1, cInf, 1, cInf, 1},
};
// clang-format on

f32 getNavMeshCost(NavMeshCharacterType type, s32 material) {
    if (u32(material) < cNumCostTableMaterials)
        return sNavMeshCosts[type][material];

    if (((type == NavMeshCharacterType::FireEnemy || type == NavMeshCharacterType::GiantEnemy ||
          type == NavMeshCharacterType::GiantSwimmer || type == NavMeshCharacterType::Lynel) &&
         material == 16) ||
        ((type == NavMeshCharacterType::NPC || type == NavMeshCharacterType::NPCGoron ||
          type == NavMeshCharacterType::NPCSwimmer ||
          type == NavMeshCharacterType::NPCGerudoPassable) &&
         material == 18) ||
        (s32(type) != NavMeshCharacterType::GiantEnemy &&
         s32(type) != NavMeshCharacterType::GiantSwimmer &&
         material == 19) ||
        material == 20) {
        return 1.0f;
    }

    return cInf;
}

}  // namespace ksys::phys
