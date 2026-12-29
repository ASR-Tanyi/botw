#pragma once

#include "Game/Actor/Damage/actDamageCallbacks.h"
#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class SetBasicThrownEnemyDCCallback : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SetBasicThrownEnemyDCCallback, ksys::act::ai::Behavior)
public:
    explicit SetBasicThrownEnemyDCCallback(const InitArg& arg);
    ~SetBasicThrownEnemyDCCallback() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    class DamageCallbackA : public ksys::act::DamageCallback {
        SEAD_RTTI_OVERRIDE(DamageCallbackA, ksys::act::DamageCallback)
    public:
        void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
                  ksys::act::DamageCallbackDataBase* data) override;
    };

    class DamageCallbackB : public ksys::act::DamageCallback {
        SEAD_RTTI_OVERRIDE(DamageCallbackB, ksys::act::DamageCallback)
    public:
        void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
                  ksys::act::DamageCallbackDataBase* data) override;
    };

    uking::act::DefenselessDamageCallback mDefenselessCallback;
    DamageCallbackA mDamageCallbackA;
    DamageCallbackB mDamageCallbackB;
};
KSYS_CHECK_SIZE_NX150(SetBasicThrownEnemyDCCallback, 0xa0);

}  // namespace uking::behavior
