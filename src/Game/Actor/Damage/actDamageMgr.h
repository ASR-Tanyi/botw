#pragma once

#include "Game/Actor/Damage/actDamageManagerBase.h"

namespace ksys::phys {
class RigidBody;
}

namespace uking::act {

// TODO: incomplete
class DamageMgr : public DamageManagerBase {
    SEAD_RTTI_OVERRIDE(DamageMgr, DamageManagerBase)
public:
    explicit DamageMgr(ksys::act::Actor* actor);
    ~DamageMgr() override;

    bool checkDamageFlags(s32 flag) override;
    // 0x00000071006d69f8
    ksys::phys::RigidBody* getDamageRigidBody();
    // 0x00000071006d8130
    s32 getAttackChemicalLinkIndexMaybe();

    // 0x00000071006d82d4
    bool hasStasisDamageQueued() const;
    // 0x00000071006d83b8
    bool checkQueuedStasisDamageFlag(s32 flag) const;

    s32 getAttackInfoIdx() const { return mAttackInfoIdx; }
    bool checkFlag210(s32 bit) const { return _210.isOnBit(bit); }
    s32 getDefenceAddLevel() const { return mDefenceAddLevel; }
    void setDefenceAddLevel(s32 level) { mDefenceAddLevel = level; }
    void setShieldGuardPower(s32 power) { mShieldGuardPower = power; }
    void setReduceAncientEnemyDamage(f32 value) { mReduceAncientEnemyDamage = value; }
    void setResistThunder(f32 value) { mResistThunder = value; }
    // 0x00000071006ee2b0
    bool sub_71006EE2B0() const;
    bool checkFlag216(u8 mask) const { return _216.isOn(mask); }

private:
    /* 0x68 */ s32 mDefenceAddLevel;
    /* 0x6c */ s32 mAttackInfoIdx;
    /* 0x70 */ s32 mShieldGuardPower;
    /* 0x74 */ f32 mReduceAncientEnemyDamage;
    /* 0x78 */ f32 mResistThunder;
    /* 0x7c */ u8 _7c[0x8c - 0x7c];
    /* 0x8c */ sead::BitFlag32 mDamageFlags;
    /* 0x90 */ u8 _90[0x210 - 0x90];
    /* 0x210 */ sead::BitFlag16 _210;
    /* 0x212 */ u8 _212[0x216 - 0x212];
    /* 0x216 */ sead::BitFlag8 _216;
    /* 0x217 */ u8 _217;
    /* 0x218 */ sead::BitFlag8 _218;
};

}  // namespace uking::act
