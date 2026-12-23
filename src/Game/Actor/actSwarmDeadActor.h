#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/ActorSystem/actBaseProcHandle.h"

namespace uking::act {

/// An actor that is created when a member of a swarm dies.
struct SwarmDeadActor {
    ksys::act::BaseProcHandle handle;
    void* _10{};
    s32 _18 = -1;
};

}  // namespace uking::act
