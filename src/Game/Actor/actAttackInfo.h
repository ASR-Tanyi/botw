#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace uking::act {

/// Information about something that was hit by the attack of an actor.
// TODO: incomplete
struct AttackInfo {
    sead::Vector3f hit_pos;
    sead::Vector3f _c;
    sead::BitFlag32 _18;
    u8 _1c[0x50 - 0x1c];
    ksys::act::BaseProcLink target;
    u8 _60[0x78 - 0x60];
};
KSYS_CHECK_SIZE_NX150(AttackInfo, 0x78);

bool hasAttackInfo(ksys::act::Actor* actor);
s32 getNumAttackInfo(ksys::act::Actor* actor);
/// Returns null if the actor cannot attack.
AttackInfo* getAttackInfo(ksys::act::Actor* actor, s32 idx);

}  // namespace uking::act
