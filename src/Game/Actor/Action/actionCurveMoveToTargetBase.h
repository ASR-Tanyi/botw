#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class CurveMoveToTargetBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(CurveMoveToTargetBase, ksys::act::ai::Action)
public:
    explicit CurveMoveToTargetBase(const InitArg& arg);
    ~CurveMoveToTargetBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const float* mMaxHeight_s{};
    // static_param at offset 0x28
    const float* mTimeScale_s{};
    // static_param at offset 0x30
    const bool* mIsDebugDrawTargetPos_s{};
    ksys::Timer mTimer;
    sead::Vector3f _44 = sead::Vector3f::zero;
    f32 _50{};
    f32 _54{};
    f32 _58{};
    f32 _5c{};
    f32 _60{};
    f32 _64{};
};

}  // namespace uking::action
