#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Physics/physMaterialMask.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {
class RigidBody;
}

namespace uking::act {

// TODO: incomplete
struct HitInfoBaseMaybe {
    HitInfoBaseMaybe();
    HitInfoBaseMaybe& operator=(HitInfoBaseMaybe& other);

    void resetFlags();

    sead::Vector3f pos{0, 0, 0};
    sead::Vector3f normal{0, 0, 1};
    u32 flags = 0;
    ksys::phys::MaterialMask material_a;
    ksys::phys::MaterialMask material_b;
};
KSYS_CHECK_SIZE_NX150(HitInfoBaseMaybe, 0x50);

/// Information about something that was hit by the attack of an actor.
// TODO: incomplete
struct AttackInfo : HitInfoBaseMaybe {
    void assign(AttackInfo& other) {
        target.operator=(other.target);
        HitInfoBaseMaybe::operator=(other);
    }

    ksys::act::BaseProcLink target;
    u8 _60[0x78 - 0x60];
};
KSYS_CHECK_SIZE_NX150(AttackInfo, 0x78);

/// Information about an attack that has hit an actor.
// TODO: incomplete
struct SensorAttackInfo : HitInfoBaseMaybe {
    bool hasAttackType(u32 types) const;
    bool isFlag2Set() const { return flags & 2; }
    bool hasAttackAttr(u32 attrs) const { return attr.isOn(attrs); }

    sead::BitFlag32 type;
    sead::BitFlag32 attr;
    u8 _58[0xb0 - 0x58];
    s32 power;
    ksys::phys::RigidBody* _b8;
    ksys::phys::RigidBody* body;
    u8 _c8[0xd8 - 0xc8];
    ksys::act::BaseProcLink _d8;
    ksys::act::BaseProcLink _e8;
    s32 _f8;
    bool _fc;
};
KSYS_CHECK_SIZE_NX150(SensorAttackInfo, 0x100);

/// A hit between two bodies.
// TODO: incomplete
struct BodyHit : HitInfoBaseMaybe {
    ksys::act::BaseProcLink actor_link;
    u8 _60[0xb0 - 0x60];
};
KSYS_CHECK_SIZE_NX150(BodyHit, 0xb0);

}  // namespace uking::act
