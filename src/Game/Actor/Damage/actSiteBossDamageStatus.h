#pragma once

#include "Game/Actor/Damage/actDamageStatus.h"
#include "Game/Actor/actMessageReceiver.h"
#include "KingSystem/XLink/xlinkHandles.h"

namespace uking::act {

/// The status manager of the Blight Ganons, which can only be shocked by Urbosa's Fury.
class SiteBossDamageStatus : public DamageStatus {
    SEAD_RTTI_OVERRIDE(SiteBossDamageStatus, DamageStatus)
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
KSYS_CHECK_SIZE_NX150(SiteBossDamageStatus, 0x78);

}  // namespace uking::act
