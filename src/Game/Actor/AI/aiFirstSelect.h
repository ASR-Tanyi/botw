#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class FirstSelect : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(FirstSelect, ksys::act::ai::Ai)
public:
    explicit FirstSelect(const InitArg& arg);
    ~FirstSelect() override;

    bool isFailed() const override { return getCurrentChild()->isFailed(); }
    bool isFinished() const override { return getCurrentChild()->isFinished(); }
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    // static_param at offset 0x38
    const bool* mResetFromDemo_s{};
    bool mIsFirst = true;
};

}  // namespace uking::ai
