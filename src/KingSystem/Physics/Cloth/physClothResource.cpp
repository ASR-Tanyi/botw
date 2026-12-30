#include "KingSystem/Physics/Cloth/physClothResource.h"

namespace ksys::phys {

ClothResource::ClothResource() = default;

s32 ClothResource::getTypeMaybe() const {
    if (_48.isOnBit(0))
        return 1;
    if (_48.isOnBit(2))
        return 2;
    if (_48.isOnBit(3))
        return 3;
    if (_48.isOnBit(4))
        return 4;
    if (_48.isOnBit(5))
        return 5;
    return 0;
}

}  // namespace ksys::phys
