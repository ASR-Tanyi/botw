#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include "Game/Actor/actHitInfo.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

// TODO: incomplete
struct SensorAttackHitList {
    void reset();

    sead::SafeArray<SensorAttackInfo, 8> hits;
    s16 num;
    bool _802;
    u8 _808[0x8e0 - 0x808];
};
KSYS_CHECK_SIZE_NX150(SensorAttackHitList, 0x8e0);

}  // namespace uking::act
