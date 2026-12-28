#pragma once

#include <basis/seadTypes.h>
#include <prim/seadBitFlag.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/Resource/Actor/resResourceDamageParam.h"

namespace ksys {
class Message;
}

namespace uking::act {

/// The damage that is caused by a status.
struct StatusDamage {
    enum Flag {
        Continuous = 1,
        Critical = 2,
        DeepLava = 4,
        Attack = 8,
        Metamorphosis = 0x20,
    };

    /// See DamageStatus::StatusType.
    s32 status = 0;
    s32 damage = 0;
    sead::BitFlag32 attack_attr;
    sead::BitFlag32 flags;
    s32 attack_info_idx = -1;
};

/// Manages the abnormal statuses (such as burning or being frozen) of an actor.
class DamageStatus {
    SEAD_RTTI_BASE(DamageStatus)
public:
    // The names are based on the damage parameters that are used for the statuses.
    enum StatusType {
        Hot = 0,
        Cold = 1,
        Burn = 2,
        Ice = 3,
        Electric = 4,
        Shock = 5,
        Wet = 6,
        PoisonBog = 7,
        ColdWater = 8,
        HotWater = 9,
        Lava = 10,
        Curse = 11,
        NumStatusTypes = 12,
    };

    explicit DamageStatus(ksys::act::Actor* actor) : mActor(actor) {}
    virtual ~DamageStatus() { ; }
    virtual bool init() { return true; }
    virtual void reset() {}
    virtual void update() {
        if (mFlags.isOff(3))
            updateStatus();
        mFlags.reset(0x24);
    }
    virtual void updateFromActor();
    virtual bool receiveMessage(const ksys::Message& message) { return false; }
    virtual bool isStatusUpdateSuspended() { return false; }
    virtual void updateStatus() {}
    virtual void setChemicalImmune(bool immune) {}
    virtual void startStatus(s32 type) {}
    virtual void endStatus(s32 type) {}

    const ksys::res::DamageParam* getDamageParam() const;
    void requestDamage(const StatusDamage& damage);
    void addLifeClamped(s32 amount);
    void endEnvironmentStatuses();
    void endCurseStatus();
    void setInvincible(bool invincible);

    void setFlag2(bool on) { mFlags = on ? mFlags.getDirect() | 2 : mFlags.getDirect() & ~2; }
    bool hasStatus(u16 type) const { return mActiveStatuses.isOnBit(type); }
    bool hasAnyStatus(u32 mask) const { return mActiveStatuses.isOn(mask); }

protected:
    void updateDamageStatusChemicalElement();

    bool isInLava() const {
        auto* actor = mActor;
        return actor->get68f() && int(actor->getWaterMaterialMaybe()) == ksys::phys::Material::Lava;
    }
    bool isInDeepLava() const {
        auto* actor = mActor;
        if (!isInLava())
            return false;
        const auto* param = getDamageParam();
        if (!param)
            return false;
        const f32 deep_depth = param->mLavaDeepDepth.ref();
        return deep_depth >= 0.0f && actor->getWaterDepthMaybe() >= deep_depth;
    }
    void applyLavaDeepDamage() {
        if (!mActor->getDamageMgr())
            return;
        StatusDamage damage;
        damage.status = Lava;
        damage.damage = getLavaDeepDamage();
        damage.flags = StatusDamage::DeepLava;
        requestDamage(damage);
    }

    // region Damage parameters
    bool isBurnable() const {
        const auto* param = getDamageParam();
        return param && param->mBurnable.ref();
    }
    bool isBurnCritical() const {
        const auto* param = getDamageParam();
        return param && param->mBurnCritical.ref();
    }
    bool isIceable() const {
        const auto* param = getDamageParam();
        return param && param->mIceable.ref();
    }
    bool isIceCritical() const {
        const auto* param = getDamageParam();
        return param && param->mIceCritical.ref();
    }
    bool isElectricable() const {
        const auto* param = getDamageParam();
        return param && param->mElectricable.ref();
    }
    bool isWetAffect() const {
        const auto* param = getDamageParam();
        return param && param->mWetAffect.ref();
    }
    bool isGerudoHeroAffect() const {
        const auto* param = getDamageParam();
        return param && param->mGerudoHeroAffect.ref();
    }
    bool isPoisonBogAffect() const {
        const auto* param = getDamageParam();
        return param && param->mPoisonBogAffect.ref();
    }
    bool isColdWaterAffect() const {
        const auto* param = getDamageParam();
        return param && param->mColdWaterAffect.ref();
    }
    bool isHotWaterHealAffect() const {
        const auto* param = getDamageParam();
        return param && param->mHotWaterHealAffect.ref();
    }
    bool isHotWaterChemCrit() const {
        const auto* param = getDamageParam();
        return param && param->mHotWaterChemCrit.ref();
    }
    bool isLavaAffect() const {
        const auto* param = getDamageParam();
        return param && param->mLavaAffect.ref();
    }
    bool isCurseAffect() const {
        const auto* param = getDamageParam();
        return param && param->mCurseAffect.ref();
    }
    s32 getBurnDamageInterval() const {
        const auto* param = getDamageParam();
        return param ? param->mBurnDamageInterval.ref() : 0;
    }
    s32 getElectricTime() const {
        const auto* param = getDamageParam();
        return param ? param->mElectricTime.ref() : 0;
    }
    s32 getGerudoHeroDamage() const {
        const auto* param = getDamageParam();
        return param ? param->mGerudoHeroDamage.ref() : 0;
    }
    s32 getGerudoHeroTime() const {
        const auto* param = getDamageParam();
        return param ? param->mGerudoHeroTime.ref() : 0;
    }
    s32 getColdWaterDamage() const {
        const auto* param = getDamageParam();
        return param ? param->mColdWaterDamage.ref() : 0;
    }
    f32 getColdWaterDamageInterval() const {
        const auto* param = getDamageParam();
        return param ? f32(param->mColdWaterDamageInterval.ref()) : 0.0f;
    }
    s32 getHotWaterHeal() const {
        const auto* param = getDamageParam();
        return param ? param->mHotWaterHeal.ref() : 0;
    }
    f32 getHotWaterHealInterval() const {
        const auto* param = getDamageParam();
        return param ? f32(param->mHotWaterHealInterval.ref()) : 0.0f;
    }
    s32 getPoisonBogDamage() const {
        const auto* param = getDamageParam();
        return param ? param->mPoisonBogDamage.ref() : 0;
    }
    f32 getPoisonBogDamageInterval() const {
        const auto* param = getDamageParam();
        return param ? f32(param->mPoisonBogDamageInterval.ref()) : 0.0f;
    }
    s32 getLavaDamage() const {
        const auto* param = getDamageParam();
        return param ? param->mLavaDamage.ref() : 0;
    }
    f32 getLavaDamageInterval() const {
        const auto* param = getDamageParam();
        return param ? f32(param->mLavaDamageInterval.ref()) : 0.0f;
    }
    s32 getLavaDeepDamage() const {
        const auto* param = getDamageParam();
        return param ? param->mLavaDeepDamage.ref() : 0;
    }
    s32 getCurseDamage() const {
        const auto* param = getDamageParam();
        return param ? param->mCurseDamage.ref() : 0;
    }
    f32 getCurseInterval() const {
        const auto* param = getDamageParam();
        return param ? f32(param->mCurseInterval.ref()) : 0.0f;
    }
    s32 getCurseContinuousDamage() const {
        const auto* param = getDamageParam();
        return param ? param->mCurseContinuousDamage.ref() : 0;
    }
    bool canDieFromBurn() const {
        const auto* param = getDamageParam();
        return param && (param->mIsDeadBurnout.ref() || param->mIsMetamorBurnout.ref());
    }
    bool canDieFromIce() const {
        const auto* param = getDamageParam();
        return param && (param->mIsDeadIce.ref() || param->mIsMetamorIce.ref());
    }
    bool canDieFromElectricity() const {
        const auto* param = getDamageParam();
        return param && (param->mIsDeadElectric.ref() || param->mIsMetamorElectric.ref());
    }
    bool isMetamorBurnout() const {
        const auto* param = getDamageParam();
        return param && param->mIsMetamorBurnout.ref();
    }
    bool isMetamorIce() const {
        const auto* param = getDamageParam();
        return param && param->mIsMetamorIce.ref();
    }
    bool isMetamorElectric() const {
        const auto* param = getDamageParam();
        return param && param->mIsMetamorElectric.ref();
    }
    bool isMetamorFromTg() const {
        const auto* param = getDamageParam();
        return param && param->mIsMatamorFromTg.ref();
    }
    bool canFreezeInColdWater() const {
        const auto* param = getDamageParam();
        return param && param->mColdWaterFrozenTime.ref() >= 0;
    }
    f32 getColdWaterFrozenTime() const {
        const auto* param = getDamageParam();
        return param ? f32(param->mColdWaterFrozenTime.ref()) : -1.0f;
    }
    bool canBoilInHotWater() const {
        const auto* param = getDamageParam();
        return param && param->mHotWaterBoiledTime.ref() >= 0;
    }
    f32 getHotWaterBoiledTime() const {
        const auto* param = getDamageParam();
        return param ? f32(param->mHotWaterBoiledTime.ref()) : -1.0f;
    }
    bool canFreezeInHeavySnow() const {
        const auto* param = getDamageParam();
        return param && param->mHeavySnowColdTime.ref() >= 0;
    }
    f32 getHeavySnowColdTime() const {
        const auto* param = getDamageParam();
        return param ? f32(param->mHeavySnowColdTime.ref()) : -1.0f;
    }
    // endregion

    void setFlag8(bool on) { mFlags = on ? mFlags.getDirect() | 8 : mFlags.getDirect() & ~8; }
    void setFlag20(bool on) {
        mFlags = !on ? mFlags.getDirect() & ~0x20 : mFlags.getDirect() | 0x20;
    }

    /* 0x08 */ sead::BitFlag16 mActiveStatuses;
    /* 0x0a */ sead::BitFlag8 mFlags;
    /* 0x10 */ ksys::act::Actor* mActor;
    /// The index of the attack that has applied a chemical element to the actor (or -1).
    /* 0x18 */ s32 mChemicalAttackInfoIdx = -1;
};
KSYS_CHECK_SIZE_NX150(DamageStatus, 0x20);

// 0x00000071006dfb58
bool isWorldChemicalFlag10SetMaybe();

}  // namespace uking::act
