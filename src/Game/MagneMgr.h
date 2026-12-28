#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>

namespace uking {

/// Manages the Magnesis rune.
// TODO: incomplete
class MagneMgr {
    SEAD_SINGLETON_DISPOSER(MagneMgr)
    MagneMgr();
    virtual ~MagneMgr();

public:
    // 0x00000071009059d4
    bool isMagneGrabbing() const;
    // 0x0000007100905c8c
    void forceOffMagneGrabbed();
};

}  // namespace uking
