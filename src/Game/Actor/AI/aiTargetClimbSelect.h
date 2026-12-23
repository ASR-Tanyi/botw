#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class TargetClimbSelect : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(TargetClimbSelect, ksys::act::ai::Ai)
public:
    explicit TargetClimbSelect(const InitArg& arg);
    ~TargetClimbSelect() override;

    bool isFailed() const override {
        return mFlags.isOn(Flag::Failed) || getCurrentChild()->isFailed();
    }
    bool isFinished() const override { return getCurrentChild()->isFinished(); }
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
};

}  // namespace uking::ai
