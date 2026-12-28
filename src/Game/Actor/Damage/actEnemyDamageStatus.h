#pragma once

#include "Game/Actor/Damage/actDamageStatus.h"
#include "Game/Actor/actMessageReceiver.h"

namespace uking::act {

/// The status manager of enemies that die as soon as they are burned, frozen or shocked.
class EnemyDamageStatus : public DamageStatus {
    SEAD_RTTI_OVERRIDE(EnemyDamageStatus, DamageStatus)
public:
    using DamageStatus::DamageStatus;

    bool init() override;
    void reset() override;
    void updateFromActor() override;
    bool receiveMessage(const ksys::Message& message) override;
    void updateStatus() override;
    void setChemicalImmune(bool immune) override;
    void startStatus(s32 type) override;
    void endStatus(s32 type) override;

private:
    void updateChemicalStatus();
    void updateWaterEnvironmentStatus();
    void updateGrudgeContactStatus();
    void updateWeatherStatus();
    void updateWaterEnvironmentStatusTimer();
    void updateGrudgeStatusTimer();
    void updateWeatherStatusTimer();
    void startElectric();
    void startLava();
    bool isTouchingGrudge();

    void startHeavySnow();
    void startBurn();
    void startIce();
    void startColdWater();
    void startHotWater();
    void startCurse();

    /* 0x1c */ f32 mEnvironmentDamageTimer = 0.0f;
    /* 0x20 */ f32 mHeavySnowTimer = 0.0f;
    /* 0x24 */ f32 mCurseDamageTimer = 0.0f;
    /* 0x28 */ f32 mCurseTimer = 0.0f;
    /* 0x30 */ MessageReceiverDamageField mDamageFieldReceiver;
    /* 0x68 */ bool mIsHeavySnowDisabled = false;
};
KSYS_CHECK_SIZE_NX150(EnemyDamageStatus, 0x70);

}  // namespace uking::act
