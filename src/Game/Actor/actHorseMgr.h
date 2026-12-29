#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::act {

/// Manages the horses of the player.
// TODO: incomplete
class HorseMgr {
    SEAD_SINGLETON_DISPOSER(HorseMgr)
    HorseMgr();
    ~HorseMgr();

public:
    // 0x0000007100e85bc0
    void deleteActiveHorse();
    // 0x0000007100e87710
    bool setFamiliarityChecked();

    ksys::act::BaseProcLink& getActiveHorseLink() { return mActiveHorseLink; }

private:
    /* 0x20 */ ksys::act::BaseProcLink mActiveHorseLink;
};

}  // namespace uking::act
