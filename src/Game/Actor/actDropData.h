#pragma once

#include <basis/seadTypes.h>
#include <heap/seadHeap.h>
#include <prim/seadBitFlag.h>
#include <prim/seadRuntimeTypeInfo.h>

namespace ksys::act {
class IDamageManager;
}

namespace uking::act {

/// Information about the items that an actor drops when it dies.
// TODO: incomplete
class DropData {
public:
    static void destroy(DropData* data);
    void setFlagsFromDamage(ksys::act::IDamageManager* damage_mgr, bool x);
};

}  // namespace uking::act
