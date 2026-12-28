#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>

namespace uking {

/// Manages the Master Cycle Zero.
// TODO: incomplete
class MotorcycleMgr {
    SEAD_SINGLETON_DISPOSER(MotorcycleMgr)
    MotorcycleMgr();
    virtual ~MotorcycleMgr();

public:
    // 0x0000007100679ac8
    bool hasMotorcycle() const;

    // FIXME: figure out what this is
    bool is17bSet() const { return _17b; }

private:
    /* 0x028 */ u8 _28[0x17b - 0x28];
    /* 0x17b */ bool _17b;
};

}  // namespace uking
