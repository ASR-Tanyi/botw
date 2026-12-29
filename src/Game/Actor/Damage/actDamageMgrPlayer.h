#pragma once

#include "Game/Actor/Damage/actDamageMgr.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"

namespace uking::act {

class DamageMgrPlayer : public DamageMgr {
    SEAD_RTTI_OVERRIDE(DamageMgrPlayer, DamageMgr)
public:
    /// Ignores the damage of attacks that have the attack type 0x4000.
    class DamageCallback : public ksys::act::DamageCallback {
        SEAD_RTTI_OVERRIDE(DamageCallback, ksys::act::DamageCallback)
    public:
        void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
                  ksys::act::DamageCallbackDataBase* data) override;
    };

    explicit DamageMgrPlayer(ksys::act::Actor* actor);
    ~DamageMgrPlayer() override;

    bool applyDamage(s32& life) override;
    void resetDamage() override;
    void calcDamage() override;
    bool addDamage(s32 type, s32 damage, s32 df48, s32 minDmg, s32 f50, s32 f54, s32 f40) override;
    bool calcDrowningDamage(s32* damage, s32* f48, s32* min_damage, s32* f50, s32* f54,
                            s32* f40) override;
    bool shouldIgnoreAttackFrom(ksys::act::BaseProcLink* attacker) override;
    s32 m52() override { return 12; }
    bool shouldIgnoreImpulseDamage(ksys::act::BaseProcLink* attacker) override;
    void applyBurnDamage(const StatusDamage& status_damage) override;
    void applyElectricDamage(const StatusDamage& status_damage) override;
    bool isIceBreakableByAtk() override;

    f32 get22c() const { return _22c; }
    void set232(bool value) { _232 = value; }

private:
    /* 0x22c */ f32 _22c = 0;
    /* 0x230 */ bool _230 = false;
    /* 0x231 */ bool _231 = false;
    /* 0x232 */ bool _232 = false;
};
KSYS_CHECK_SIZE_NX150(DamageMgrPlayer, 0x238);

}  // namespace uking::act
