#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Physics/physDefines.h"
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
    SensorAttackInfo();

    bool hasAttackType(u32 types) const;
    bool hasAttackAttr(u32 attrs) const;
    bool isFlag2Set() const { return flags & 2; }

    /* 0x50 */ sead::BitFlag32 type;
    /* 0x54 */ sead::BitFlag32 attr;
    /// The matrix of the attacker (or of the wielder if the attacker is a weapon).
    /* 0x58 */ sead::Matrix34f attacker_mtx;
    /* 0x88 */ sead::Vector3f velocity{0, 0, 0};
    /* 0x94 */ sead::Vector3f direction{0, 0, 1};
    /* 0xa0 */ sead::Vector3f impulse{0, 0, 0};
    /* 0xac */ s32 _ac = 0;
    /* 0xb0 */ s32 power = 0;
    /* 0xb4 */ s32 _b4 = 0;
    /* 0xb8 */ s32 _b8 = 1;
    /// See DamageManagerBase::getAttackDirType.
    /* 0xbc */ s32 dir_type = -1;
    /* 0xc0 */ ksys::phys::RigidBody* body = nullptr;
    /* 0xc8 */ ksys::phys::RigidBody* attack_body = nullptr;
    /* 0xd0 */ ksys::phys::ContactLayer attack_layer = ksys::phys::ContactLayer::SensorNoHit;
    /// The attacker, or its wielder if the attacker is a weapon.
    /* 0xd8 */ ksys::act::BaseProcLink _d8;
    /// The attacker.
    /* 0xe8 */ ksys::act::BaseProcLink _e8;
    /* 0xf8 */ s32 _f8 = -1;
    /* 0xfc */ sead::BitFlag8 _fc;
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
