#pragma once

#include <xlink2/xlink2HandleELink.h>

namespace ksys::act {
class Actor;
}

namespace ksys::eft {

/// @param actor Optional
/// @return an empty handle if the actor does not have any effects.
xlink2::HandleELink searchAndEmitELink(act::Actor* actor, const char* name);

}  // namespace ksys::eft
