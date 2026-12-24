#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>

namespace uking {

/// Manages the runes of the Sheikah Slate.
// TODO: incomplete
class RuneMgr {
    SEAD_SINGLETON_DISPOSER(RuneMgr)
    RuneMgr();
    virtual ~RuneMgr();

public:
    // 0x000000710067587c
    void requestScopeMaybe();
    // 0x00000071006758b0
    void requestScopeMaybe2();
};

}  // namespace uking
