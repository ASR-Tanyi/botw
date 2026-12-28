#pragma once

#include "Game/Actor/Damage/actDamageMgrWeapon.h"

namespace uking::act {

class DamageMgrShield : public DamageMgrWeapon {
    SEAD_RTTI_OVERRIDE(DamageMgrShield, DamageMgrWeapon)
public:
    explicit DamageMgrShield(ksys::act::Actor* actor);
    ~DamageMgrShield() override;

    s32 getNumCallbacks() override { return 1; }
    void resetDamage() override {
        DamageManagerBase::resetDamage();
        resetDamageInfo();
        mSurfTimer = 0.0f;
        mLandingTimer = 0.0f;
        _74 = false;
    }
    void calcDamage() override;
    void setLifeDamage(f32 scale) override;
    s32 getLifeDamage() override { return mLifeDamage; }
    bool m53() override { return _74; }

private:
    bool calcSurfDamage(s32* damage, s32* f48, s32* min_damage, s32* f50, s32* f54, s32* f40);
    bool calcGuardDamage(s32* damage, s32* f48, s32* min_damage, s32* f50, s32* f54, s32* f40);

    /* 0x68 */ f32 mSurfTimer = 0.0f;
    /* 0x6c */ f32 mLandingTimer = 0.0f;
    /* 0x70 */ s32 mLifeDamage;
    /* 0x74 */ bool _74 = false;
};
KSYS_CHECK_SIZE_NX150(DamageMgrShield, 0x78);

}  // namespace uking::act
