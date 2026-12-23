#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class ViewMove : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(ViewMove, ksys::act::ai::Ai)
public:
    explicit ViewMove(const InitArg& arg);
    ~ViewMove() override;

    bool isFailed() const override {
        return mFlags.isOn(Flag::Failed) || getCurrentChild()->isFailed();
    }
    bool isFinished() const override {
        return mFlags.isOn(Flag::Finished) ||
               (isCurrentChild("移動") && getCurrentChild()->isFinished());
    }
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    // static_param at offset 0x38
    const float* mTurnStartAngle_s{};
    // static_param at offset 0x40
    const bool* mCheckOnce_s{};
    // dynamic_param at offset 0x48
    sead::Vector3f* mTargetPos_d{};
    ksys::Timer mTurnTimer;
    bool mIsTurnTimerActive = false;
};

}  // namespace uking::ai
