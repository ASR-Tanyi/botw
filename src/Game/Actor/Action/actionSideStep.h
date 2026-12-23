#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include "Game/Actor/Damage/actDamageCallbacks.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class SideStep : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(SideStep, ksys::act::ai::Action)
public:
    explicit SideStep(const InitArg& arg);
    ~SideStep() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool isChangeable() const override { return false; }

protected:
    void calc_() override;

    // static_param at offset 0x20
    const float* mRotSpeedRatio_s{};
    // static_param at offset 0x28
    const float* mStopSpeedRatio_s{};
    // static_param at offset 0x30
    const float* mStopRotSpeedRatio_s{};
    // static_param at offset 0x38
    const float* mGravity_s{};
    // static_param at offset 0x40
    const float* mJumpHeight_s{};
    // dynamic_param at offset 0x48
    sead::Vector3f* mTargetPos_d{};
    ksys::VFRValue _50{0.0f};
    sead::Matrix33f mRotMtx;
    act::IgnoreSmallHitDamageCallback mDamageCallback;
    sead::Vector3f _a8{0, 0, 0};
    sead::Vector3f _b4{0, 0, 0};
    sead::Vector3f _c0{0, 0, 0};
    f32 _cc = 0;
    f32 _d0 = 0;
    s8 _d4 = -1;
};

}  // namespace uking::action
