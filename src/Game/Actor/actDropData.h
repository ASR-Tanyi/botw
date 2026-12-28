#pragma once

#include <basis/seadTypes.h>
#include <heap/seadHeap.h>
#include <prim/seadBitFlag.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/actIDropData.h"

namespace ksys::act {
class Actor;
class IDamageManager;
}

namespace uking::act {

/// Information about the items that an actor drops when it dies.
// TODO: incomplete
class DropData : public ksys::act::IDropData {
    SEAD_RTTI_OVERRIDE(DropData, ksys::act::IDropData)
public:
    static void destroy(DropData* data);
    void setFlag1(bool on) { _c = on ? _c.getDirect() | 1 : _c.getDirect() & ~1; }
    void setFlag4() { _c.set(4); }
    void setFlagsFromDamage(ksys::act::IDamageManager* damage_mgr, bool x);

private:
    /* 0x08 */ s32 _8;
    /* 0x0c */ sead::BitFlag16 _c;
};

// 0x00000071006db6e0
DropData* makeDropData(ksys::act::Actor* actor, sead::Heap* heap);

}  // namespace uking::act
