#pragma once

#include "Game/Actor/Damage/actCommonDamageStatus.h"

namespace uking::act {

class PlayerBase;

/// The status manager of the player, who is also affected by hot and cold temperatures.
class PlayerDamageStatus : public CommonDamageStatus {
    SEAD_RTTI_OVERRIDE(PlayerDamageStatus, CommonDamageStatus)
public:
    explicit PlayerDamageStatus(ksys::act::Actor* actor);
    ~PlayerDamageStatus() override;

    bool isStatusUpdateSuspended() override;
    void updateStatus() override;
    void startStatus(s32 type) override;
    void endStatus(s32 type) override;
    bool isOwnerInAir() override;
    bool hasLeftEnvironmentStatusSource() override;
    bool canEndChemicalStatus(s32 type) override;
    void startElectricShockStatus() override;
    void startFrozenStatus() override;
    void checkStatusStartConditions() override;

    bool hasTemperatureStatusMaybe() const;
    // The name is a guess based on the statuses that are checked.
    bool hasContinuousDamageStatusMaybe() const;

private:
    void updateTemperatureDamage();
    void checkChemicalTemperatureStatus();
    /// @return the temperature damage per frame.
    f32 getColdDamageRate();
    f32 getHeatDamageRate();

    PlayerBase* getPlayer() const;
    f32 getColdTemperatureLimit() const;
    f32 getHotTemperatureLimit() const;
    f32 getTempDamage() const;
    f32 getColdTempDamageAdd() const;
    f32 getHotTempDamageAdd() const;
    void startHot();
    void startCold();
    void startShock();

    /* 0x13c */ f32 mTemperatureDamage = 0.0f;
    /* 0x140 */ f32 mShockTimer = 0.0f;
    /* 0x144 */ f32 mElectricInvalidTimer = 0.0f;
    /* 0x148 */ f32 mIceInvalidTimer = 0.0f;
};
KSYS_CHECK_SIZE_NX150(PlayerDamageStatus, 0x150);

}  // namespace uking::act
