#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class BoomerangMove : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(BoomerangMove, ksys::act::ai::Action)
public:
    explicit BoomerangMove(const InitArg& arg);
    ~BoomerangMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const float* mPreCurveTimer_s{};
    // static_param at offset 0x28
    const float* mRadSpeed_s{};
    // static_param at offset 0x30
    const float* mCurveSpeedRate_s{};
    // static_param at offset 0x38
    const float* mStraightSpeedRate_s{};
    // static_param at offset 0x40
    const float* mCurvePredictFrame_s{};
    // static_param at offset 0x48
    const float* mCurveCheckYDist_s{};
    // static_param at offset 0x50
    const float* mStraightPredictFrame_s{};
    // static_param at offset 0x58
    const float* mStraightCheckYDist_s{};
    // static_param at offset 0x60
    const float* mFlyLimitTime_s{};
    // static_param at offset 0x68
    sead::SafeString mCatchAttentionName_s{};
    // static_param at offset 0x78
    const sead::Vector3f* mTargetOffset_s{};
    // dynamic_param at offset 0x80
    sead::Vector3f* mTargetPos_d{};
    s32 _88{};
    f32 _8c = 1.0f;
    f32 _90{};
    sead::Vector3f _94{0, 0, 0};
    sead::Vector3f _a0{0, 0, 0};
    ksys::Timer _ac;
    void* _b8{};
    s32 _c0{};
    ksys::Timer _c4;
    ksys::VFRValue _d0;
    sead::Vector3f _dc = sead::Vector3f::zero;
    f32 _e8{};
    f32 _ec = 1.0f;
};

}  // namespace uking::action
