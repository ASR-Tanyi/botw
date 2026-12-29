#pragma once

namespace ksys::act {
class Actor;
}

namespace uking::event {

/// @return whether an event is currently being played.
bool hasActiveEvent();
bool isEventDemo006_0Active();
bool isActiveEventDemo000Or001Or002();

/// Lets the player pass the time at a fire.
bool callDemo007_1(ksys::act::Actor* actor);

}  // namespace uking::event
