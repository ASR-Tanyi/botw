#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class RemainsFireBattleStepSelector : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(RemainsFireBattleStepSelector, ksys::act::ai::Ai)
public:
    explicit RemainsFireBattleStepSelector(const InitArg& arg);
    ~RemainsFireBattleStepSelector() override;

    bool isFailed() const override { return getCurrentChild()->isFailed(); }
    bool isFinished() const override { return getCurrentChild()->isFinished(); }
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    s32 mStep = 0;
    s32 mPrevStep = 0;
};

}  // namespace uking::ai
