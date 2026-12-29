#pragma once

#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace ksys::act {

/// The armor of a player.
// TODO: incomplete
class PlayerArmors {
public:
    // 0x0000007100e31574
    void sleep(BaseProc::SleepWakeReason reason);
    // 0x0000007100e3170c
    void wakeUp(BaseProc::SleepWakeReason reason);

    // 0x0000007100e2f358
    bool hasHeadMantle();
    // 0x0000007100e2f428
    bool isSelfMantleDisabled();

    BaseProcLink& getUpperArmorLink() { return mUpperArmorLink; }
    bool get133() const { return _133; }

private:
    u8 _0[0x10];
    /* 0x10 */ BaseProcLink mHeadArmorLink;
    /* 0x20 */ BaseProcLink mUpperArmorLink;
    /* 0x30 */ BaseProcLink mLowerArmorLink;
    u8 _40[0x133 - 0x40];
    /* 0x133 */ bool _133;
};

}  // namespace ksys::act
