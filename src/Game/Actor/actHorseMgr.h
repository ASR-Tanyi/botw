#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>

namespace uking::act {

/// Manages the horses of the player.
// TODO: incomplete
class HorseMgr {
    SEAD_SINGLETON_DISPOSER(HorseMgr)
    HorseMgr();
    virtual ~HorseMgr();

public:
    // 0x0000007100e85bc0
    void deleteActiveHorse();
    // 0x0000007100e87710
    bool setFamiliarityChecked();
};

}  // namespace uking::act
