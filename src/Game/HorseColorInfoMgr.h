#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>

namespace uking {

/// Manages the colors of the horses of the player.
// TODO: incomplete
class HorseColorInfoMgr {
    SEAD_SINGLETON_DISPOSER(HorseColorInfoMgr)
    HorseColorInfoMgr();
    virtual ~HorseColorInfoMgr();

public:
    // 0x000000710094d018
    void requestCreateModel();
};

}  // namespace uking
