#pragma once

#include "Game/Actor/Behavior/behaviorSetDamageCallback.h"
#include "Game/Actor/Damage/actDamageCallbacks.h"

namespace uking::behavior {

class SetAllNoDamageDCCallback : public SetDamageCallback {
    SEAD_RTTI_OVERRIDE(SetAllNoDamageDCCallback, SetDamageCallback)
public:
    explicit SetAllNoDamageDCCallback(const InitArg& arg);
    ~SetAllNoDamageDCCallback() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    ksys::act::DamageCallback* getDamageCallback() override { return &mDamageCallback; }

protected:
    uking::act::AllNoDamageDamageCallback mDamageCallback;
};
KSYS_CHECK_SIZE_NX150(SetAllNoDamageDCCallback, 0x58);

}  // namespace uking::behavior
