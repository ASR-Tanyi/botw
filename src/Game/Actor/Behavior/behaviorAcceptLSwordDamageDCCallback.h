#pragma once

#include "Game/Actor/Behavior/behaviorSetDamageCallback.h"
#include "Game/Actor/Damage/actDamageCallbacks.h"

namespace uking::behavior {

class AcceptLSwordDamageDCCallback : public SetDamageCallback {
    SEAD_RTTI_OVERRIDE(AcceptLSwordDamageDCCallback, SetDamageCallback)
public:
    explicit AcceptLSwordDamageDCCallback(const InitArg& arg);
    ~AcceptLSwordDamageDCCallback() override;

    ksys::act::DamageCallback* getDamageCallback() override { return &mDamageCallback; }

protected:
    uking::act::AcceptLSwordDamageCallback mDamageCallback;
};
KSYS_CHECK_SIZE_NX150(AcceptLSwordDamageDCCallback, 0x58);

}  // namespace uking::behavior
