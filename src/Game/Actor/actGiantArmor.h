#pragma once

#include "Game/Actor/actDynamicActor.h"

namespace uking::act {

/// A piece of armor that is worn by a giant enemy.
// TODO: incomplete
class GiantArmor : public DynamicActor {
    SEAD_RTTI_OVERRIDE(GiantArmor, DynamicActor)
public:
    // The flags use the same bits as DamageStatus::StatusType.
    bool isBurning() const { return mActiveStatusesMaybe.isOn(4); }
    bool isElectrified() const { return mActiveStatusesMaybe.isOn(0x10); }

private:
    /* 0xb90 */ u8 _b90[0xc08 - 0xb90];
    /* 0xc08 */ sead::BitFlag16 mActiveStatusesMaybe;
};

}  // namespace uking::act
