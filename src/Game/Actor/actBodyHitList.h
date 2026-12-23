#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include "Game/Actor/actHitInfo.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

struct BodyHitList {
    void clear();

    sead::SafeArray<BodyHit, 8> hits;
    s16 num;
    bool has_collision;
    void* _588;
};
KSYS_CHECK_SIZE_NX150(BodyHitList, 0x590);

}  // namespace uking::act
