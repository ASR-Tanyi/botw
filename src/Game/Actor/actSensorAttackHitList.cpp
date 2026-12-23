#include "Game/Actor/actSensorAttackHitList.h"

namespace uking::act {

void SensorAttackHitList::reset() {
    for (s32 i = 0; i < num; ++i) {
        auto& hit = hits[i];
        hit.resetFlags();
        hit.type.makeAllZero();
        hit.attr.makeAllZero();
        hit._fc = false;
        hit._d8.reset();
        hit._e8.reset();
        hit._f8 = -1;
    }
    num = 0;
    _802 = false;
}

}  // namespace uking::act
