#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class DgnObj_DLC_CogWheel_Rotate : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(DgnObj_DLC_CogWheel_Rotate, ksys::act::ai::Action)
public:
    explicit DgnObj_DLC_CogWheel_Rotate(const InitArg& arg);
    ~DgnObj_DLC_CogWheel_Rotate() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const float* mTargetAngularDisplPerSec_s{};
    // dynamic_param at offset 0x28
    bool* mIsRegisteredFrame_d{};
    // map_unit_param at offset 0x30
    const float* mGearRatio_m{};
    // map_unit_param at offset 0x38
    const bool* mIsClockWiseRotation_m{};
    // aitree_variable at offset 0x40
    float* mRotationOffset_a{};
    s32 _48{};
    f32 _4c{};
    f32 _50 = 0.033333f;
    f32 _54 = 1.0f;
    f32 _58 = 1.0f;
    s32 _5c{};
    f32 _60{};
    f32 _64{};
    f32 _68{};
    f32 _6c{};
    f32 _70{};
    f32 _74{};
    f32 _78 = 1.0f;
    f32 _7c{};
    f32 _80{};
    f32 _84{};
    f32 _88 = 1.0f;
    f32 _8c{};
    f32 _90{};
    f32 _94{};
    f32 _98 = 1.0f;
    s32 _9c = -1;
    bool _a0{};
};

}  // namespace uking::action
