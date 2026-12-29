#pragma once

#include "Game/Actor/AI/aiItemRoot.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class ItemOnTree : public ItemRoot {
    SEAD_RTTI_OVERRIDE(ItemOnTree, ItemRoot)
public:
    explicit ItemOnTree(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message* message) override;

protected:
    // static_param at offset 0x50
    const int* mFallPowerMin_s{};
    // static_param at offset 0x58
    const int* mFallPowerMax_s{};
    // static_param at offset 0x60
    const int* mFallOddsMin_s{};
    // static_param at offset 0x68
    const int* mFallOddsMax_s{};
    // static_param at offset 0x70
    const float* mFallIntervalRange_s{};
    // static_param at offset 0x78
    const float* mFallCheckSpeedTh_s{};
    // static_param at offset 0x80
    sead::SafeString mAttOnTree_s{};
    // static_param at offset 0x90
    sead::SafeString mAttOnGround_s{};
    s32 _a0 = 0;
    s32 _a4 = 0;
    s32 _a8 = 0;
    f32 _ac = 0.0f;
    f32 _b0 = 0.0f;
    bool _b4 = false;
    bool _b5 = false;
};

}  // namespace uking::ai
