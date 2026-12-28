#pragma once

#include <container/seadSafeArray.h>
#include "Game/Actor/Damage/actDamageStatus.h"
#include "Game/Actor/actMessageReceiver.h"
#include "KingSystem/XLink/xlinkHandles.h"

namespace uking::act {

struct ChemicalAttackInfo;

// FIXME: figure out what this is. PlayerDamageStatus also has it
class DamageStatus_UnknownBase2 {
public:
    virtual ~DamageStatus_UnknownBase2() = default;
};

/// The status manager of actors that can burn, be frozen or be shocked.
class CommonDamageStatus : public DamageStatus, public DamageStatus_UnknownBase2 {
    SEAD_RTTI_OVERRIDE(CommonDamageStatus, DamageStatus)
public:
    explicit CommonDamageStatus(ksys::act::Actor* actor);
    ~CommonDamageStatus() override;

    bool init() override;
    void reset() override;
    void updateFromActor() override;
    bool receiveMessage(const ksys::Message& message) override;
    void updateStatus() override;
    void setChemicalImmune(bool immune) override;
    void startStatus(s32 type) override;
    void endStatus(s32 type) override;
    virtual bool isOwnerInAir() { return false; }
    virtual bool hasLeftEnvironmentStatusSource();
    virtual bool canEndChemicalStatus(s32 type);
    virtual bool isStatusTypeDisabled(s32 type) { return mDisabledStatusTypes.isOnBit(type); }
    virtual void startElectricShockStatus();
    virtual void startFrozenStatus();
    virtual void checkStatusStartConditions();

    bool canStartBurn();
    f32 getIceBreakDamageRatio();
    bool isIceBreakableByAtk();
    bool isElecCancelableByAtk();

protected:
    void updateFireIceElectricStatusTimers();
    void updateEnvironmentStatusDamage();
    void updateCurseContinuousDamage();
    f32 getColdWaterDamageIntervalRate();
    f32 getHotWaterHealIntervalRate();
    void startBurn(bool a1);
    void startWet();
    void startLava();
    void startGerudoHeroElectricShock();
    void calcChemicalStatus();
    void checkEnvironmentStatusStart();
    void checkCurseStatus();
    /// Checks whether the actor has been hit by an attack that starts (or extends) a status.
    bool checkCanApplyChemicalStatus(ChemicalAttackInfo* info);
    bool isTouchingGrudge();
    bool findChemicalStatusAttackInfo(ChemicalAttackInfo* info, bool* has_tag);

    bool isImmune(s32 type) const {
        return mDamageRates[type] <= 0.0f || mImmuneFlags.isOnBit(type - Burn);
    }
    bool canStartIce() { return !isStatusTypeDisabled(Ice) && isIceable(); }
    bool canStartElectric() { return !isStatusTypeDisabled(Electric) && isElectricable(); }
    bool isInPoisonWater() const;
    bool isInColdWater() const;
    bool isInHotWater() const;
    bool isInLava() const;
    bool isInDeepLava() const;
    void startPoisonBog();
    void startColdWater();
    void startHotWater();
    void startCurse();
    void applyLavaDeepDamage();
    s32 getWetDamage() const;
    /// @param element See Chemical::getC0.
    bool isElementActive(s32 element) const;
    bool isElectrified() const;
    /// Applies only the damage of a chemical attack.
    void requestAttackDamage(s32 status);
    s32 getParamDamage(s32 status) const;
    /// Gets the damage of an attack that starts (or extends) a status.
    bool getAttackDamage(s32 status, s32* damage, sead::BitFlag32* attr, s32* attack_info_idx);

    // region Damage parameters (scaled with the damage rates)
    s32 getBurnDamage() const {
        auto* actor = mActor;
        if (!getDamageParam())
            return 0;
        return s32(f32(actor->getBurnDamage(mBurnLevel)) * mDamageRates[Burn]);
    }
    s32 getBurnTime() const {
        const auto* param = getDamageParam();
        return param ? s32(f32(param->mBurnTime.ref()) * mDamageRates[Burn]) : 0;
    }
    s32 getBurnContinuousDamage() const {
        const auto* param = getDamageParam();
        return param ? s32(f32(param->mBurnContinuousDamage.ref()) * mDamageRates[Burn]) : 0;
    }
    s32 getIceDamage() const {
        const auto* param = getDamageParam();
        return param ? s32(f32(param->mIceDamage.ref()) * mDamageRates[Ice]) : 0;
    }
    s32 getIceTime() const {
        const auto* param = getDamageParam();
        return param ? s32(f32(param->mIceTime.ref()) * mDamageRates[Ice]) : 0;
    }
    s32 getElectricDamage() const {
        const auto* param = getDamageParam();
        return param ? s32(f32(param->mElectricDamage.ref()) * mDamageRates[Electric]) : 0;
    }
    // endregion

    enum ImmuneFlag {
        ImmuneFlag_Burn = 1,
        ImmuneFlag_Ice = 2,
        ImmuneFlag_Electric = 4,
        ImmuneFlag_GerudoHero = 8,
    };

    /* 0x028 */ f32 mBurnTimer = 0.0f;
    /* 0x02c */ f32 mBurnDamageTimer = 0.0f;
    /* 0x030 */ s32 mBurnLevel = 0;
    /* 0x034 */ f32 mIceTimer = 0.0f;
    /* 0x038 */ f32 mIceTimerRate = 1.0f;
    /* 0x03c */ f32 mElectricTimer = 0.0f;
    /* 0x040 */ f32 mEnvironmentDamageTimer = 0.0f;
    /* 0x044 */ f32 mCurseDamageTimer = 0.0f;
    /* 0x048 */ f32 mCurseTimer = 0.0f;
    /* 0x050 */ MessageReceiverDamageField mDamageFieldReceiver;
    /* 0x088 */ MessageReceiverGerudoHeroShockMaybe mGerudoHeroReceiver;
    /// The statuses that cannot be started because they have just ended.
    /* 0x0c0 */ sead::BitFlag16 mEndedChemicalStatuses;
    /* 0x0c4 */ sead::SafeArray<f32, NumStatusTypes> mDamageRates;
    /* 0x0f8 */ ksys::xlink::Handles mIceHandles;
    /* 0x118 */ ksys::xlink::Handles mElectricHandles;
    /* 0x138 */ sead::BitFlag8 mImmuneFlags;
    /* 0x139 */ sead::BitFlag8 mDisabledStatusTypes;
    /* 0x13a */ bool mHasIceEnded = false;
};
KSYS_CHECK_SIZE_NX150(CommonDamageStatus, 0x140);

}  // namespace uking::act
