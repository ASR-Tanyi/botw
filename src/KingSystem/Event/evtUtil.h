#pragma once

#include <prim/seadSafeString.h>

namespace ksys::act {
class Actor;
class BaseProcLink;
}  // namespace ksys::act

namespace ksys::evt {

/// Returns the link that events use for an actor, or a dummy link if there is none.
act::BaseProcLink& getEventActorLink(act::Actor* actor);

/// Finds an actor that takes part in the current event. Returns a dummy link if there is none.
act::BaseProcLink& getEventActorLink(const sead::SafeString& actor_name,
                                     const sead::SafeString& unique_name);

bool hasActiveEvent();

bool isActiveEvent(const sead::SafeString& name, const sead::SafeString& entry_point);

}  // namespace ksys::evt
