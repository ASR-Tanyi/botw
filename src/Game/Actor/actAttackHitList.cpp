#include "Game/Actor/actAttackHitList.h"

namespace uking::act {

void AttackHitList::reset() {
    for (s32 i = 0; i < num; ++i) {
        hits[i].resetFlags();
        hits[i].actor_link.reset();
    }
    num = 0;
    _3c2 = false;
}

void AttackHitList::assign(AttackHitList& other) {
    num = other.num;
    for (s32 i = 0; i < num; ++i)
        hits[i].assign(other.hits[i]);
}

}  // namespace uking::act
