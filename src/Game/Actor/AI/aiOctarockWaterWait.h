#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class OctarockWaterWait : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(OctarockWaterWait, ksys::act::ai::Ai)
public:
    explicit OctarockWaterWait(const InitArg& arg);
    ~OctarockWaterWait() override;

    bool isChangeable() const override {
        return isCurrentChild("待機") && getCurrentChild()->isChangeable();
    }
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    // static_param at offset 0x38
    const int* mNoRiseTime_s{};
    // static_param at offset 0x40
    const int* mRiseDelayTimeMin_s{};
    // static_param at offset 0x48
    const int* mRiseDelayTimeMax_s{};
    // static_param at offset 0x50
    const int* mFinishFloatDelayTimeMin_s{};
    // static_param at offset 0x58
    const int* mFinishFloatDelayTimeMax_s{};
    // static_param at offset 0x60
    const float* mMinHeightFromWater_s{};
    // aitree_variable at offset 0x68
    void* mOctarockFormChangeUnit_a{};
    f32 mNoRiseTimer = 0.0f;
    f32 mRiseDelayTimer = 0.0f;
    s32 mRiseDelayTimerMin = 0;
    s32 mRiseDelayTimerMax = 0;
    f32 mFinishFloatDelayTimer = 0.0f;
    s32 mFinishFloatDelayTimerMin = 0;
    s32 mFinishFloatDelayTimerMax = 0;
    f32 _8c = -1.0f;
};

}  // namespace uking::ai
