#pragma once

#include "Game/Actor/actEnemy.h"

namespace uking::act {

// TODO: incomplete
class LastBoss : public Enemy {
    SEAD_RTTI_OVERRIDE(LastBoss, Enemy)
public:
    void onGerudoHeroElectricShock() {
        if (_1528.isOn(0x10) || _14e8.isOn(0x400))
            return;
        if (_14e8.isOn(8))
            _14e8.set(0x40000);
        else
            _1528.set(0x300);
    }

private:
    /* 0x14c8 */ u8 _14c8[0x14e8 - 0x14c8];
    /* 0x14e8 */ sead::BitFlag32 _14e8;
    /* 0x14ec */ u8 _14ec[0x1528 - 0x14ec];
    /* 0x1528 */ sead::BitFlag16 _1528;
};

}  // namespace uking::act
