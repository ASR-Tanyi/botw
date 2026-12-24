#pragma once

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>
#include "KingSystem/System/Timer.h"

namespace uking::act {

/// A countdown timer that starts at a random value.
struct RandomTimer {
    void setRange(s32 time1, s32 time2) {
        min = sead::Mathi::min(time1, time2);
        max = sead::Mathi::max(time1, time2);
    }

    void reset() {
        const s32 min_ = min;
        const s32 max_ = max;
        value = min_ == max_ ? min_ : sead::GlobalRandom::instance()->getS32Range(min_, max_);
    }

    void update() { ksys::Timer::update(&value, -1.0f); }

    /// Restarts the timer if `should_reset` is true, or updates it otherwise.
    void resetOrUpdate(bool should_reset) {
        if (should_reset)
            reset();
        else
            update();
    }

    bool hasEnded() const { return value <= 0; }

    f32 value = 0.0f;
    s32 min = 0;
    s32 max = 0;
};

}  // namespace uking::act
