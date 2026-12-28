#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

namespace ksys {

// TODO: incomplete
class StatisticsMgr {
    SEAD_SINGLETON_DISPOSER(StatisticsMgr)
    StatisticsMgr();

public:
    class Stats;

    // 0x0000007100e33960
    const Stats* getStatsPointer(const sead::SafeString& name) const;
    // 0x0000007100e34230
    void query(f32* value, s32 a2, const Stats* stats, const sead::Vector3f& pos) const;
};

}  // namespace ksys
