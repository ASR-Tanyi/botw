#pragma once

#include "Game/Actor/Behavior/behaviorSetDamageCallback.h"
#include "Game/Actor/Damage/actDamageCallbacks.h"

namespace uking::behavior {

class SetGuardJustDamageCallback : public SetDamageCallback {
    SEAD_RTTI_OVERRIDE(SetGuardJustDamageCallback, SetDamageCallback)
public:
    explicit SetGuardJustDamageCallback(const InitArg& arg);
    ~SetGuardJustDamageCallback() override;

    bool init_(sead::Heap* heap) override;
    void loadParams() override;
    ksys::act::DamageCallback* getDamageCallback() override { return &mDamageCallback; }

protected:
    const s32* mDamage_s{};
    uking::act::GuardJustDamageCallback mDamageCallback;
};
KSYS_CHECK_SIZE_NX150(SetGuardJustDamageCallback, 0x60);

}  // namespace uking::behavior
