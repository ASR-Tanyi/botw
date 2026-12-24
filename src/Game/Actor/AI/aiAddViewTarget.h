#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class AddViewTarget : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(AddViewTarget, ksys::act::ai::Ai)
public:
    explicit AddViewTarget(const InitArg& arg);
    ~AddViewTarget() override;

    bool isFailed() const override { return getCurrentChild()->isFailed(); }
    bool isFinished() const override { return getCurrentChild()->isFinished(); }
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
protected:
    virtual void getViewTargetPos(sead::Vector3f* pos) {}
};

}  // namespace uking::ai
