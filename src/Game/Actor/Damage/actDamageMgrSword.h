#pragma once

#include "Game/Actor/Damage/actDamageMgrWeapon.h"

namespace uking::act {

class DamageMgrSword : public DamageMgrWeapon {
    SEAD_RTTI_OVERRIDE(DamageMgrSword, DamageMgrWeapon)
public:
    explicit DamageMgrSword(ksys::act::Actor* actor);
    ~DamageMgrSword() override = default;

    s32 getNumCallbacks() override { return 2; }
    void resetDamage() override;
    void calcDamage() override;
    bool getPosition(sead::Vector3f* pos) override;
    bool getDamageDir(sead::Vector3f* dir) override;
    const ksys::phys::MaterialMask* getAttackOtherMaterialMask() override;
    void setLifeDamage(f32 scale) override;
    s32 getLifeDamage() override { return mLifeDamage; }
    bool isOneHitBreakMaybe() override { return _70; }
    /// Whether an attack has used up some of the life of the weapon.
    virtual bool shouldSubtractLifeOnAttack();

private:
    bool calcWeaponDamage(s32* damage, s32* f48, s32* min_damage, s32* f50, s32* f54, s32* f40);

    /* 0x68 */ s32 mLifeDamage;
    /* 0x6c */ s32 mDamageLevelMaybe = 0;
    /* 0x70 */ bool _70 = false;
};
KSYS_CHECK_SIZE_NX150(DamageMgrSword, 0x78);

}  // namespace uking::act
