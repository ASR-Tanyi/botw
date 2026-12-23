#include "Game/Actor/actBodyHitList.h"

namespace uking::act {

void BodyHitList::clear() {
    for (s32 i = 0; i < num; ++i) {
        hits[i].resetFlags();
        hits[i].actor_link.reset();
    }
    num = 0;
    has_collision = false;
}

}  // namespace uking::act
