#pragma once

#include "Game/Actor/Action/actionKnockBackHitImpactForce.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class Guard : public KnockBackHitImpactForce {
    SEAD_RTTI_OVERRIDE(Guard, KnockBackHitImpactForce)
public:
    explicit Guard(const InitArg& arg);

    bool isChangeable() const override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void loadParams_() override;

protected:
    void calc_() override;
    virtual void playGuardShockAS();

    // static_param at offset 0x90
    const float* mRotSubsAngRate_s{};
    s32 _98;
    s32 _9c;
    s32 _a0;
};

}  // namespace uking::action
