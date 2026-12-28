#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>

namespace uking {

// TODO: incomplete
class PauseCtrl {
    SEAD_SINGLETON_DISPOSER(PauseCtrl)
    PauseCtrl();
    virtual ~PauseCtrl();

public:
    // 0x000000710090c504
    bool testFlag(s32 flag) const;
};

}  // namespace uking
