#pragma once

#include <basis/seadTypes.h>
#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>
#include "KingSystem/System/Timer.h"

namespace ksys::act {
class Actor;
}

namespace uking::act {

/// A timer that only keeps track of its current value.
struct SimpleTimer {
    SimpleTimer() = default;
    SimpleTimer(const SimpleTimer&) = default;
    ~SimpleTimer() {}
    SimpleTimer& operator=(const SimpleTimer&) = default;

    void update(f32 rate = -1.0f) { ksys::Timer::update(&value, rate); }
    bool hasEnded() const { return value <= 0; }

    f32 value{};
};

/// A timer with a random start value.
struct RandomTimer : SimpleTimer {
    void setRange(s32 min_, s32 max_) {
        min = sead::Mathi::min(min_, max_);
        max = sead::Mathi::max(min_, max_);
    }

    void reset() {
        value = min == max ? min : sead::GlobalRandom::instance()->getS32Range(min, max);
    }

    /// @return true if the timer was updated.
    bool updateOrReset(bool should_update) {
        if (should_update) {
            update();
            return true;
        }
        reset();
        return false;
    }

    s32 min{};
    s32 max{};
};

/// Like SimpleTimer, but takes the time of the actor into account.
struct SimpleActorTimer {
    explicit SimpleActorTimer(ksys::act::Actor* actor_) : actor(actor_) {}

    void update(f32 rate = -1.0f);

    ksys::act::Actor* actor;
    f32 value{};
};

/// Like RandomTimer, but takes the time of the actor into account.
struct RandomActorTimer {
    explicit RandomActorTimer(ksys::act::Actor* actor) : timer(actor) {}

    void setRange(s32 min_, s32 max_) {
        min = sead::Mathi::min(min_, max_);
        max = sead::Mathi::max(min_, max_);
    }

    void reset() {
        timer.value = min == max ? min : sead::GlobalRandom::instance()->getS32Range(min, max);
    }

    void updateOrReset(bool should_update) {
        if (should_update)
            timer.update();
        else
            reset();
    }

    SimpleActorTimer timer;
    s32 min{};
    s32 max{};
};

}  // namespace uking::act
