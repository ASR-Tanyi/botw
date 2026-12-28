#pragma once

#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::act {

// TODO: incomplete
class GiantEnemy : public Enemy {
    SEAD_RTTI_OVERRIDE(GiantEnemy, Enemy)
public:
    static constexpr s32 NumArmors = 4;

    ksys::act::BaseProcLink& getArmorLink(s32 idx) { return mArmors[idx]; }

private:
    /* 0x14c8 */ u8 _14c8[0x14d0 - 0x14c8];
    /* 0x14d0 */ ksys::act::BaseProcLink mArmors[NumArmors];
};

}  // namespace uking::act
