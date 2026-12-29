#pragma once

#include "Game/Actor/Behavior/behaviorSetDamageCallback.h"

namespace uking::behavior {

class SetJustAvoidHit1DamageDCCB : public SetDamageCallback {
    SEAD_RTTI_OVERRIDE(SetJustAvoidHit1DamageDCCB, SetDamageCallback)
public:
    explicit SetJustAvoidHit1DamageDCCB(const InitArg& arg);
    ~SetJustAvoidHit1DamageDCCB() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    ksys::act::DamageCallback* getDamageCallback() override { return &mDamageCallback; }

protected:
    class DamageCallback : public ksys::act::DamageCallback {
        SEAD_RTTI_OVERRIDE(DamageCallback, ksys::act::DamageCallback)
    public:
        void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
                  ksys::act::DamageCallbackDataBase* data) override;
    };

    DamageCallback mDamageCallback;
};
KSYS_CHECK_SIZE_NX150(SetJustAvoidHit1DamageDCCB, 0x58);

}  // namespace uking::behavior
