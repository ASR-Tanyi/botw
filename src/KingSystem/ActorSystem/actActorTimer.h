#pragma once

#include <basis/seadTypes.h>

namespace ksys::act {

class Actor;

/// Similar to ksys::Timer, but takes the time of the actor into account.
struct ActorTimer {
    explicit ActorTimer(Actor* actor) : actor(actor) {}

    void reset(f32 value_, f32 rate_ = -1.0) {
        value = previous_value = value_;
        rate = rate_;
    }

    void update();

    Actor* actor;
    f32 value{};
    f32 previous_value{};
    f32 rate{};
};

}  // namespace ksys::act
