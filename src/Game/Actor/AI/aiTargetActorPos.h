#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class TargetActorPos : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(TargetActorPos, ksys::act::ai::Ai)
public:
    explicit TargetActorPos(const InitArg& arg);
    ~TargetActorPos() override;

    bool isFailed() const override { return getCurrentChild()->isFailed(); }
    bool isFinished() const override { return getCurrentChild()->isFinished(); }
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    virtual bool isCurrentChildChangeable() { return getCurrentChild()->isChangeable(); }
    virtual void getTargetPos(sead::Vector3f* pos) = 0;

    // static_param at offset 0x38
    const bool* mOnEnterOnly_s{};
};

}  // namespace uking::ai
