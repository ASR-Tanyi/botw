#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class ViewWait : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(ViewWait, ksys::act::ai::Ai)
public:
    explicit ViewWait(const InitArg& arg);

    bool isFinished() const override {
        return mFlags.isOn(Flag::Finished) ||
               (isCurrentChild("待機") && getCurrentChild()->isFinished());
    }
    bool isChangeable() const override { return getCurrentChild()->isChangeable(); }
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void loadParams_() override;

protected:
    virtual const sead::Vector3f& getTargetPos() { return *mTargetPos_d; }
    virtual bool handleStateTransition();
    virtual void changeToWait();
    virtual void changeToTurn();
    virtual bool isFacingTarget();
    virtual void addChildParams(ksys::act::ai::InlineParamPack* params) {}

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
