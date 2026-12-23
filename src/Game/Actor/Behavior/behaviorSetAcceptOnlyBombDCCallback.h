#pragma once

#include "Game/Actor/Behavior/behaviorSetDamageCallback.h"
#include "Game/Actor/Damage/actDamageCallbacks.h"

namespace uking::behavior {

class SetAcceptOnlyBombDCCallback : public SetDamageCallback {
    SEAD_RTTI_OVERRIDE(SetAcceptOnlyBombDCCallback, SetDamageCallback)
public:
    explicit SetAcceptOnlyBombDCCallback(const InitArg& arg);
    ~SetAcceptOnlyBombDCCallback() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    ksys::act::DamageCallback* getDamageCallback() override { return &mDamageCallback; }

protected:
    const bool* mIsThroughEffectiveDamage_s{};
    const bool* mIsThroughDieAttribute_s{};
    uking::act::AcceptOnlyBombDamageCallback mDamageCallback;
};
KSYS_CHECK_SIZE_NX150(SetAcceptOnlyBombDCCallback, 0x68);

}  // namespace uking::behavior
