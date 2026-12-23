#pragma once

#include "Game/Actor/Behavior/behaviorSetDamageCallback.h"
#include "Game/Actor/Damage/actDamageCallbacks.h"

namespace uking::behavior {

class SetIgnoreMultiDamageDCCallback : public SetDamageCallback {
    SEAD_RTTI_OVERRIDE(SetIgnoreMultiDamageDCCallback, SetDamageCallback)
public:
    explicit SetIgnoreMultiDamageDCCallback(const InitArg& arg);
    ~SetIgnoreMultiDamageDCCallback() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    ksys::act::DamageCallback* getDamageCallback() override { return &mDamageCallback; }

protected:
    uking::act::IgnoreMultiDamageDamageCallback mDamageCallback;
    const bool* mEnableCritical_s{};
    const bool* mEnableSmallHit_s{};
    const bool* mEnableMiddleHit_s{};
    const bool* mEnableLargeHit_s{};
    const bool* mEnableBlowOff_s{};
    const bool* mEnableGust_s{};
};
KSYS_CHECK_SIZE_NX150(SetIgnoreMultiDamageDCCallback, 0x88);

}  // namespace uking::behavior
