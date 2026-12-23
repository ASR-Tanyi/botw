#include "Game/Actor/actHitInfo.h"

namespace uking::act {

HitInfoBaseMaybe::HitInfoBaseMaybe() = default;

void HitInfoBaseMaybe::resetFlags() {
    flags = 0;
}

HitInfoBaseMaybe& HitInfoBaseMaybe::operator=(HitInfoBaseMaybe& other) {
    flags = other.flags;
    pos = other.pos;
    normal = other.normal;
    material_a = other.material_a;
    material_b = other.material_b;
    return *this;
}

bool SensorAttackInfo::hasAttackType(u32 types) const {
    return type.isOn(types);
}

}  // namespace uking::act
