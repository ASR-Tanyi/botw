#pragma once

#include <math/seadMatrix.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actCCAccessor.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class FlyMoveBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(FlyMoveBase, ksys::act::ai::Action)
public:
    explicit FlyMoveBase(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const float* mSpeed_s{};
    // static_param at offset 0x28
    const float* mRotSpd_s{};
    // static_param at offset 0x30
    const float* mFinRotate_s{};
    // static_param at offset 0x38
    const float* mHorizontalFinRadius_s{};
    // static_param at offset 0x40
    const float* mTargetHeightOffset_s{};
    // static_param at offset 0x48
    const float* mRotRatio_s{};
    // static_param at offset 0x50
    const float* mVerticalFinLength_s{};
    // dynamic_param at offset 0x58
    sead::Vector3f* mTargetPos_d{};
    ksys::VFRValue _60;
    ksys::Timer mTimer;
    s32 _78{};
    s32 _7c{};
    f32 _80{};
    sead::Matrix33f _84;
    ksys::VFRValue _a8;
    ksys::act::CCAccessor mCCAccessor;
};

}  // namespace uking::action
