#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>

namespace uking {

/// Manages the Cryonis rune.
// TODO: incomplete
class IceMakerMgr {
    SEAD_SINGLETON_DISPOSER(IceMakerMgr)
    IceMakerMgr();
    virtual ~IceMakerMgr();

public:
    // 0x000000710066f8c4
    void deleteAllIceBlocks();
};

}  // namespace uking
