#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class StalPartRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(StalPartRoot, ksys::act::ai::Ai)
public:
    explicit StalPartRoot(const InitArg& arg);
    ~StalPartRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message* message) override;
    /// Adds or removes the damage callbacks and changes the contact layers of the main body.
    // 0x00000071005a8a8c
    void setInvincible(bool invincible);

protected:
    /// Prevents the actor from being damaged.
    class DamageCallback : public ksys::act::DamageCallback {
    public:
        void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
                  ksys::act::DamageCallbackDataBase* data) override {
            if (s32(*a1) < 1 || *a4 == 3)
                return;
            *a1 = 0;
            *a5 = -1;
            *a4 = -1;
        }
    };

    void calc_() override;

    DamageCallback mAttackCallback;
    DamageCallback mImpulseCallback;
    // static_param at offset 0x88
    const float* mInvincibleTime_s{};
    /// The value that Enemy::_e90 had when this was entered.
    s32 mPrevE90 = 0;
    ksys::Timer mInvincibleTimer{0, 0};
    bool mIsInvincible = false;
};

}  // namespace uking::ai
