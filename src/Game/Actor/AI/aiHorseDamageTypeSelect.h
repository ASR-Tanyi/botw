#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class HorseDamageTypeSelect : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(HorseDamageTypeSelect, ksys::act::ai::Ai)
public:
    explicit HorseDamageTypeSelect(const InitArg& arg);
    ~HorseDamageTypeSelect() override;

    bool isFailed() const override {
        const auto* child = getCurrentChild();
        return mFlags.isOn(Flag::Failed) || (child && child->isFailed());
    }
    bool isFinished() const override {
        const auto* child = getCurrentChild();
        return mFlags.isOn(Flag::Finished) || (child && child->isFinished());
    }
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
};

}  // namespace uking::ai
