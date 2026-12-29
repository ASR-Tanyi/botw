#pragma once

#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/Damage/actDamageStatus.h"
#include "Game/Actor/Damage/actStasisDamageRecords.h"
#include "Game/Actor/actMessageReceiver.h"
#include "Game/Actor/actMessageSender.h"

namespace ksys::phys {
class RigidBody;
}

namespace ksys::res {
class DamageParam;
}

namespace uking::act {

class DynamicActor;
struct SensorAttackInfo;

/// The data that is passed to the damage callbacks of a DamageMgr.
class DamageCallbackData : public ksys::act::DamageCallbackDataBase {
    SEAD_RTTI_OVERRIDE(DamageCallbackData, ksys::act::DamageCallbackDataBase)
public:
    sead::BitFlag32 damage_flags;
};

/// Calculates the damage that is dealt to actors other than weapons.
class DamageMgr : public DamageManagerBase {
    SEAD_RTTI_OVERRIDE(DamageMgr, DamageManagerBase)
public:
    /// See mDamageType.
    enum DamageType {
        /// Lightning, wind and drowning
        Environment = 1,
        Attack = 2,
        /// An attack of the actor was guarded.
        AttackGuarded = 3,
        /// Something has collided with the actor.
        Impulse = 4,
        Fall = 5,
        /// See StatusDamage.
        Status = 6,
        /// See Struct20.
        Requested = 7,
        /// The damage was accumulated while the actor was affected by Stasis.
        Stasis = 9,
        AttackInStasis = 10,
        ImpulseInStasis = 11,
    };

    explicit DamageMgr(ksys::act::Actor* actor);
    ~DamageMgr() override = default;

    bool checkDamageFlags(s32 flag) override;
    f32 getStasisBlowPowerRatio() override;
    bool getStasisBlowVelocity(sead::Vector3f* velocity) override;
    bool handleMessage(const ksys::Message& message) override;
    void accumulateStasisBlowVelocity(const sead::Vector3f& velocity, const sead::Vector3f& pos,
                                      bool is_attack, bool a4, bool a5, s32 attack_type) override;
    s32 getNumCallbacks() override { return 7; }
    void resetDamage() override;
    void calcDamage() override;
    bool allocStruct20(sead::Heap* heap) override;
    void preDelete1() override;
    bool getPosition(sead::Vector3f* pos) override;
    bool getDamageDir(sead::Vector3f* dir) override;
    bool getDamageDirNormalized(sead::Vector3f* dir) override;
    bool getDamageDirection(sead::Vector3f* dir) override;
    bool getHitDirection(sead::Vector3f* dir) override;
    bool getDamageImpulse(sead::Vector3f* impulse) override;
    const ksys::phys::MaterialMask* getAttackOtherMaterialMask() override;
    const ksys::phys::MaterialMask* tgSensorMaterialOnHitMaybe() override;
    bool getAttackSourceMtx(sead::Matrix34f* mtx) override;
    ksys::act::BaseProcLink* getAttacker() override;
    ksys::act::BaseProcLink* getDamageSourceProcLink() override;
    bool isDamageSourceObjectMaybe(const ksys::phys::RigidBody* body) override;
    bool isSlowTime() override;
    bool getAttackDirType(s32* type) override;
    bool getAttackInfoFlagFC() override;
    bool isDamageItemFlagCheckDisabled() override { return checkDamageFlags(14); }
    void applyAttackInfoStateChangeDamage() override;
    void applyRequestedDamage(const StatusDamage& status_damage) override;
    void handleDamageForPlayer(u32* a2, u32* a3, u32* a4, u32* a5, u32* a6) override;
    void onApplyDamage() override;
    s32 getDamageFromTypeIndex(s32 type) override;

    virtual bool calcDrowningDamage(s32* damage, s32* f48, s32* min_damage, s32* f50, s32* f54,
                                    s32* f40);
    virtual bool shouldIgnoreAttackFrom(ksys::act::BaseProcLink* attacker);
    virtual s32 m52() { return 0x28; }
    virtual bool shouldIgnoreImpulseDamage(ksys::act::BaseProcLink* attacker) { return false; }
    virtual void applyBurnDamage(const StatusDamage& status_damage);
    virtual void applyElectricDamage(const StatusDamage& status_damage);
    virtual bool isIceBreakableByAtk();

    ksys::phys::RigidBody* getDamageRigidBody();
    s32 getAttackChemicalLinkIndexMaybe();
    void setImpulseThresholdScale(f32 scale);
    bool hasStasisDamageQueued() const;
    s32 getLastStasisDamageAmount() const;
    s32 getLastStasisDamageReactionType() const;
    s32 getLastStasisDamageField50() const;
    bool checkQueuedStasisDamageFlag(s32 flag) const;
    s32 getStasisDamageRecordCount() const;

    s32 getAttackInfoIdx() const { return mAttackInfoIdx; }
    bool checkFlag210(s32 bit) const { return _210.isOnBit(bit); }
    s32 getDefenceAddLevel() const { return mDefenceAddLevel; }
    void setDefenceAddLevel(s32 level) { mDefenceAddLevel = level; }
    void setShieldGuardPower(s32 power) { mShieldGuardPower = power; }
    void setReduceAncientEnemyDamage(f32 value) { mReduceAncientEnemyDamage = value; }
    void setResistThunder(f32 value) { mResistThunder = value; }
    // 0x00000071006ee2b0
    bool sub_71006EE2B0() const;
    bool checkFlag216(u16 mask) const { return _216.isOn(mask); }
    sead::BitFlag32 getDamageFlags() const { return mDamageFlags; }

protected:
    friend class StasisDamageRecords;

    void resetDamageState();
    void updateMaxImpulseFromDamageParam();
    void updateFallDamageState();
    bool calcSpecialDamage(s32* damage, s32* f48, s32* min_damage, s32* f50, s32* f54, s32* f40);
    bool calcAttackDamage(s32* damage, s32* f48, s32* min_damage, s32* f50, s32* f54, s32* f40);
    bool calcImpulseDamage(s32* damage, s32* f48, s32* min_damage, s32* f50, s32* f54, s32* f40);
    s32 getImpulse2Damage();
    bool calcFallDamage(s32* damage, s32* f48, s32* min_damage, s32* f50, s32* f54, s32* f40);
    void calcReactionOnlyAttack(SensorAttackInfo* info, s32* damage, s32* f48, s32* min_damage,
                                s32* f50, s32* f54);
    void calcNormalAttackDamage(ksys::act::Actor* actor, SensorAttackInfo* info, s32* damage,
                                s32* f48, s32* f50, s32* f54);
    s32 reduceAttackDamage(SensorAttackInfo* info, s32 damage);
    bool checkWeakPointHit(SensorAttackInfo* info, const ksys::res::DamageParam* param,
                           bool* no_ui);
    void applyWeakPointDamage(SensorAttackInfo* info, const ksys::res::DamageParam* param,
                              s32* damage, s32* f54);
    s32 getStatusDamageAmount(const StatusDamage& status_damage) const;
    bool checkAttackInfoStateChange(s32* damage, s32* f48, s32* min_damage, s32* f50, s32* f54,
                                    s32* f40);
    void callDamageCallbacksForType(s32 event, s32 type, u32* damage, s32* f48, u32* min_damage,
                                    u32* f50, u32* f54);
    /// Adds the damage after the callbacks have had the opportunity to change it.
    /// @param type See mDamageType.
    bool applyDamageOfType(s32 type, s32 callback_event, bool a3, u32 damage, s32 f48,
                           u32 min_damage, u32 f50, u32 f54, s32 f40);
    s8 getImpulseDamageLevel(s32 damage);
    void applyIceBreakDamageRatio(s32 type, s32* damage, s32* f48, s32* min_damage, s32* f50,
                                  s32* f54);
    void applyIceDamage(const StatusDamage& status_damage);
    /// Sets which attack has caused the status damage.
    void setStatusAttackInfo(const StatusDamage& status_damage);
    bool getWeakPointTransform(sead::Vector3f* pos, sead::Vector3f* calc_offset,
                               sead::Vector3f* offset, const ksys::res::DamageParam* param,
                               s32 idx);
    /// @return the reaction to the attack or -1
    s32 getDamageReactionTypeFromAttack(SensorAttackInfo* info);
    s32 getElementAttackReactionType(SensorAttackInfo* info);
    bool isReactionOnlyAttack(SensorAttackInfo* info);

    bool hasRagdollContact(DynamicActor* actor) const;
    /// The information about the attack that has caused the current status damage.
    SensorAttackInfo* getStatusAttackInfo() const;
    SensorAttackInfo* getCurrentAttackInfo() const;
    void setFlag216(u16 flag, bool on) {
        _216 = on ? _216.getDirect() | flag : _216.getDirect() & ~flag;
    }

    /* 0x068 */ s32 mDefenceAddLevel = 0;
    /* 0x06c */ s32 mAttackInfoIdx = -1;
    /* 0x070 */ s32 mShieldGuardPower = 0;
    /* 0x074 */ f32 mReduceAncientEnemyDamage = 1.0f;
    /* 0x078 */ f32 mResistThunder = 0.0f;
    /* 0x07c */ s32 mAttackPowerMaybe = 0;
    /* 0x080 */ f32 mImpulseThresholdScale = 1.0f;
    /* 0x084 */ f32 mFallHighestPosY;
    /* 0x088 */ s32 mStatusAttackInfoIdx = -1;
    /* 0x08c */ sead::BitFlag32 mDamageFlags;
    /* 0x090 */ sead::Vector3f mStasisDamagePos{0, 0, 0};
    /* 0x09c */ sead::Vector3f mStasisDamageDir = sead::Vector3f::ez;
    /* 0x0a8 */ sead::Vector3f mStasisHitDir = sead::Vector3f::ez;
    /* 0x0b4 */ sead::Vector3f mStasisDamageImpulse{0, 0, 0};
    /* 0x0c0 */ sead::Vector3f mWindDirectionMaybe = sead::Vector3f::zero;
    /* 0x0cc */ sead::Vector3f mRequestedDamageImpulse = sead::Vector3f::zero;
    /* 0x0d8 */ MessageSenderAttackJustGuarded mAttackJustGuardedSender;
    /* 0x0f0 */ MessageReceiverAttackJustGuarded mAttackJustGuardedReceiver;
    /* 0x128 */ MessageSenderAttackGuarded mAttackGuardedSender;
    /* 0x140 */ MessageReceiverAttackGuarded mAttackGuardedReceiver;
    /* 0x178 */ MessageSenderAttackHadNoEffect mAttackHadNoEffectSender;
    /* 0x1a8 */ MessageReceiverAttackHadNoEffect mAttackHadNoEffectReceiver;
    /* 0x1f8 */ MessageSenderWeaponHitNoDamage mWeaponHitNoDamageSender;
    /* 0x210 */ sead::BitFlag16 _210;
    /// Damage types that are ignored.
    /* 0x212 */ sead::BitFlag16 mDisabledDamageTypes;
    /// Damage types that can only cause reactions.
    /* 0x214 */ sead::BitFlag16 mNoDamageTypes;
    /* 0x216 */ sead::BitFlag16 _216;
    /* 0x218 */ sead::BitFlag8 _218;
    /* 0x219 */ bool mHasStasisDamage = false;
    /* 0x220 */ StasisDamageRecords* mStasisDamageRecords = nullptr;
    /* 0x228 */ f32 mMotorcycleHitTimerMaybe = 0.0f;
};
KSYS_CHECK_SIZE_NX150(DamageMgr, 0x230);

inline s32 DamageMgr::getStatusDamageAmount(const StatusDamage& status_damage) const {
    s32 damage = status_damage.damage;
    if (mNoDamageTypes.isOnBit(Status) && !status_damage.flags.isOn(StatusDamage::Continuous))
        damage = 0;
    return damage;
}

inline void DamageMgr::setStatusAttackInfo(const StatusDamage& status_damage) {
    setFlag216(0x100, status_damage.flags.isOn(StatusDamage::Attack));
    if (status_damage.flags.isOn(StatusDamage::Attack))
        mStatusAttackInfoIdx = status_damage.attack_info_idx;
}

}  // namespace uking::act
