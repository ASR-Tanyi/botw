#pragma once

#include "Game/Actor/Damage/actDamageStatus.h"
#include "Game/Actor/actMessageReceiver.h"
#include "KingSystem/XLink/xlinkHandles.h"

namespace uking::act {

/// The status manager of Calamity Ganon, which can only be shocked by Urbosa's Fury.
class LastBossDamageStatus : public DamageStatus {
    SEAD_RTTI_OVERRIDE(LastBossDamageStatus, DamageStatus)
public:
    using DamageStatus::DamageStatus;

    bool init() override;
    void reset() override;
    void updateFromActor() override;
    bool receiveMessage(const ksys::Message& message) override;
    void updateStatus() override;

    void stopElectricShockEffect();
    void setDisabled(bool disabled) { mIsDisabled = disabled; }

private:
    void applyGerudoHeroElectricShock();

    /* 0x1c */ bool mIsDisabled = false;
    /* 0x20 */ MessageReceiverGerudoHeroShockMaybe mGerudoHeroReceiver;
    /* 0x58 */ ksys::xlink::Handles mElectricHandles;
};
KSYS_CHECK_SIZE_NX150(LastBossDamageStatus, 0x78);

}  // namespace uking::act
