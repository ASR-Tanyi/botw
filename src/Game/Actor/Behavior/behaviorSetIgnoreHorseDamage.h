#pragma once

#include "Game/Actor/Behavior/behaviorSetDamageCallback.h"
#include "Game/Actor/Damage/actDamageCallbacks.h"

namespace uking::behavior {

class SetIgnoreHorseDamage : public SetDamageCallback {
    SEAD_RTTI_OVERRIDE(SetIgnoreHorseDamage, SetDamageCallback)
public:
    explicit SetIgnoreHorseDamage(const InitArg& arg);
    ~SetIgnoreHorseDamage() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    ksys::act::DamageCallback* getDamageCallback() override { return &mDamageCallback; }

protected:
    uking::act::IgnoreHorseDamageCallback mDamageCallback;
};
KSYS_CHECK_SIZE_NX150(SetIgnoreHorseDamage, 0x58);

}  // namespace uking::behavior
