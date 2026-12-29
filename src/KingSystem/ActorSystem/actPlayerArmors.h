#pragma once

#include "KingSystem/ActorSystem/actBaseProc.h"

namespace ksys::act {

// TODO: incomplete
class PlayerArmors {
public:
    // 0x0000007100e31574
    void sleep(BaseProc::SleepWakeReason reason);
    // 0x0000007100e3170c
    void wakeUp(BaseProc::SleepWakeReason reason);
};

}  // namespace ksys::act
