#pragma once

#include "Game/Actor/actEnemy.h"

namespace uking::act {

// TODO: incomplete
class SiteBoss : public Enemy {
    SEAD_RTTI_OVERRIDE(SiteBoss, Enemy)
public:
    void onGerudoHeroElectricShock() {
        if (!_14f8.isOn(0x200))
            _1558.set(0x4000000);
    }

private:
    /* 0x14c8 */ u8 _14c8[0x14f8 - 0x14c8];
    /* 0x14f8 */ sead::BitFlag32 _14f8;
    /* 0x14fc */ u8 _14fc[0x1558 - 0x14fc];
    /* 0x1558 */ sead::BitFlag32 _1558;
};

}  // namespace uking::act
