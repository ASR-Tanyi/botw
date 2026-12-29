#pragma once

#include "Game/Actor/Behavior/behaviorSetDamageCallback.h"

namespace uking::behavior {

class SetPlayerLargeAttackDeathDCCB : public SetDamageCallback {
    SEAD_RTTI_OVERRIDE(SetPlayerLargeAttackDeathDCCB, SetDamageCallback)
public:
    explicit SetPlayerLargeAttackDeathDCCB(const InitArg& arg);
    ~SetPlayerLargeAttackDeathDCCB() override;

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
KSYS_CHECK_SIZE_NX150(SetPlayerLargeAttackDeathDCCB, 0x58);

}  // namespace uking::behavior
