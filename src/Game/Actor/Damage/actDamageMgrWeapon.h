#pragma once

#include "Game/Actor/Damage/actDamageManagerBase.h"

namespace uking::act {

/// Base class for the damage managers of weapons.
class DamageMgrWeapon : public DamageManagerBase {
    SEAD_RTTI_OVERRIDE(DamageMgrWeapon, DamageManagerBase)
public:
    explicit DamageMgrWeapon(ksys::act::Actor* actor);
    ~DamageMgrWeapon() override = default;

    bool canTakeDamage() override { return true; }

    /// Sets how much life is lost when the weapon is used.
    virtual void setLifeDamage(f32 scale) {}
    virtual s32 getLifeDamage() { return 1; }
    /// Whether the weapon always breaks when it takes damage.
    virtual bool isOneHitBreakMaybe() { return false; }
    virtual bool m53() { return false; }
};
KSYS_CHECK_SIZE_NX150(DamageMgrWeapon, 0x68);

}  // namespace uking::act
