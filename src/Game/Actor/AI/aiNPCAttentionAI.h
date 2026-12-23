#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class NPCAttentionAI : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(NPCAttentionAI, ksys::act::ai::Ai)
public:
    explicit NPCAttentionAI(const InitArg& arg);
    ~NPCAttentionAI() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void loadParams_() override;

protected:
    // static_param at offset 0x38
    const int* mDurationTime_s{};
    s32 _40 = 0;
    s32 _44 = 0;
    // static_param at offset 0x48
    const float* mTurnAngleDiff_s{};
    // static_param at offset 0x50
    const bool* mIsUseSight_s{};
    s32 _58 = 0;
    s32 _5c = 0;
    // dynamic_param at offset 0x60
    sead::Vector3f* mTargetPos_d{};
    ksys::Timer _68;
    f32 _74 = 0.0f;
};

}  // namespace uking::ai
