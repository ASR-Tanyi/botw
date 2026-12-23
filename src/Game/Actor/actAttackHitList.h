#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include "Game/Actor/actHitInfo.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

struct AttackHitList {
    void reset();
    void assign(AttackHitList& other);

    sead::SafeArray<AttackInfo, 8> hits;
    s16 num;
    bool _3c2;
};

}  // namespace uking::act
