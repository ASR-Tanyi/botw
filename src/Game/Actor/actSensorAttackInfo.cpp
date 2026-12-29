#include "Game/Actor/actHitInfo.h"

namespace uking::act {

SensorAttackInfo::SensorAttackInfo() = default;

bool SensorAttackInfo::hasAttackType(u32 types) const {
    return type.isOn(types);
}

bool SensorAttackInfo::hasAttackAttr(u32 attrs) const {
    return attr.isOn(attrs);
}

}  // namespace uking::act
