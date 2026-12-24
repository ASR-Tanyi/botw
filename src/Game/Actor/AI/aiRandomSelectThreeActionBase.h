#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class RandomSelectThreeActionBase : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(RandomSelectThreeActionBase, ksys::act::ai::Ai)
public:
    explicit RandomSelectThreeActionBase(const InitArg& arg);
    ~RandomSelectThreeActionBase() override;

    bool isFailed() const override;
    bool isFinished() const override;
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    virtual f32 getRateActionA() const { return 1.0f; }
    virtual f32 getRateActionB() const { return 1.0f; }
    virtual f32 getRateActionC() const { return 1.0f; }

    // static_param at offset 0x38
    const float* mCorrectRatioA_s{};
    // static_param at offset 0x40
    const float* mCorrectRatioB_s{};
    // static_param at offset 0x48
    const float* mCorrectRatioC_s{};
    s32 mActionCounts[3];
};

}  // namespace uking::ai
