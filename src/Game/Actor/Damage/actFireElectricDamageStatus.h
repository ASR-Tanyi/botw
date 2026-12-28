#pragma once

#include "Game/Actor/Damage/actDamageStatus.h"
#include "Game/Actor/actMessageReceiver.h"
#include "KingSystem/XLink/xlinkHandles.h"

namespace uking::act {

/// The status manager of giant enemies, which are burned or shocked if their armor is.
class FireElectricDamageStatus : public DamageStatus {
    SEAD_RTTI_OVERRIDE(FireElectricDamageStatus, DamageStatus)
public:
    using DamageStatus::DamageStatus;

    bool init() override;
    void reset() override;
    void updateFromActor() override;
    bool receiveMessage(const ksys::Message& message) override;
    void updateStatus() override;
    void startStatus(s32 type) override;
    void endStatus(s32 type) override;

private:
    void updateFireDamageAndElectricShock();
    void startElectric();
    bool isAnyGiantArmorBurning();
    bool isAnyGiantArmorElectrified();
    void applyGerudoHeroElectricShock();

    void startBurn();

    /* 0x1c */ f32 mTimer = 0.0f;
    /* 0x20 */ ksys::xlink::Handles mElectricHandles;
    /* 0x40 */ MessageReceiverGerudoHeroShockMaybe mGerudoHeroReceiver;
};
KSYS_CHECK_SIZE_NX150(FireElectricDamageStatus, 0x78);

}  // namespace uking::act
