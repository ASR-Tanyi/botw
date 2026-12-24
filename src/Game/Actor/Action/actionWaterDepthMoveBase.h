#pragma once

#include "Game/Actor/actWaterExitReactionState.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actCCAccessor.h"

namespace ksys::as {
struct ASEventInfo;
}

namespace uking::action {

class WaterDepthMoveBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(WaterDepthMoveBase, ksys::act::ai::Action)
public:
    explicit WaterDepthMoveBase(const InitArg& arg);
    ~WaterDepthMoveBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    // 0x00000071002b390c
    void calcUpDownMoveProfile(f32 target_depth, f32 frames);
    virtual void startUpDownMove(const ksys::as::ASEventInfo& event);

    // static_param at offset 0x20
    const float* mInWaterDepth_s{};
    // static_param at offset 0x28
    const float* mPosReduceRatio_s{};
    // static_param at offset 0x30
    const float* mRotReduceRatio_s{};
    // static_param at offset 0x38
    const float* mAccRatio_s{};
    // static_param at offset 0x40
    const float* mWaterFloatRadius_s{};
    // static_param at offset 0x48
    const float* mWaterFloatCycleTime_s{};
    // static_param at offset 0x50
    sead::SafeString mASName_s{};
    f32 _60 = 0;
    f32 _64 = 0;
    f32 _68 = 0;
    f32 mDepth = 0;
    f32 _70 = 0;
    ksys::act::CCAccessor mCCAccessor;
    act::WaterExitReactionState mWaterExitReactionState;
};

}  // namespace uking::action
