#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class AirOctaBurnReaction : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(AirOctaBurnReaction, ksys::act::ai::Ai)
public:
    explicit AirOctaBurnReaction(const InitArg& arg);
    ~AirOctaBurnReaction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    // static_param at offset 0x38
    const float* mDisconnectTime_s{};
    // static_param at offset 0x40
    const float* mDisconnectRandTime_s{};
    // static_param at offset 0x48
    const float* mSingleBurnTime_s{};
    // static_param at offset 0x50
    const float* mChangeRandTime_s{};
    // aitree_variable at offset 0x58
    void* mAirOctaDataMgr_a{};
    s32 _60 = 0;
    f32 mBurnTimer = 0.0f;
    f32 mChangeTime = 0.0f;
    f32 mDisconnectTime = 0.0f;
};

}  // namespace uking::ai
