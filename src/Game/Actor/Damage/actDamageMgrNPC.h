#pragma once

#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/actMessageSender.h"

namespace uking::act {

struct SensorAttackInfo;

class DamageMgrNPC : public DamageManagerBase {
    SEAD_RTTI_OVERRIDE(DamageMgrNPC, DamageManagerBase)
public:
    /// See mDamageType.
    enum DamageType {
        Attack = 0,
        /// Something has collided with the actor.
        Impulse = 2,
        Gust = 3,
    };

    explicit DamageMgrNPC(ksys::act::Actor* actor);

    s32 getNumCallbacks() override { return 3; }
    void resetDamage() override {
        DamageManagerBase::resetDamage();
        resetDamageInfo();
        mWindDirectionMaybe.set(0, 0, 0);
    }
    void calcDamage() override;
    bool getPosition(sead::Vector3f* pos) override;
    bool getDamageDir(sead::Vector3f* dir) override;
    bool getHitDirection(sead::Vector3f* dir) override;
    bool getDamageImpulse(sead::Vector3f* impulse) override;
    const ksys::phys::MaterialMask* getAttackOtherMaterialMask() override;
    bool getAttackSourceMtx(sead::Matrix34f* mtx) override;
    ksys::act::BaseProcLink* getAttacker() override;
    ksys::act::BaseProcLink* getDamageSourceProcLink() override;
    bool getAttackDirType(s32* type) override;
    bool getAttackInfoFlagFC() override;

private:
    bool calcAttackDamage(s32* damage, s32* f48, s32* min_damage, s32* f50, s32* f54);
    s32 getDamageReactionTypeFromAttack(SensorAttackInfo* info);

    /* 0x68 */ MessageSenderWeaponHitNoDamage mWeaponHitNoDamageSender;
    /* 0x80 */ sead::Vector3f mWindDirectionMaybe = sead::Vector3f::zero;
};
KSYS_CHECK_SIZE_NX150(DamageMgrNPC, 0x90);

}  // namespace uking::act
