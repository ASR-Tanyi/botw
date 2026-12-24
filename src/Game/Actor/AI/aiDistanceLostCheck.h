#pragma once

#include "Game/Actor/actTimer.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class DistanceLostCheck : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(DistanceLostCheck, ksys::act::ai::Ai)
public:
    explicit DistanceLostCheck(const InitArg& arg);
    ~DistanceLostCheck() override;

    bool isFailed() const override {
        return mFlags.isOn(Flag::Failed) || getCurrentChild()->isFailed();
    }
    bool isFinished() const override { return getCurrentChild()->isFinished(); }
    bool isChangeable() const override { return getCurrentChild()->isChangeable(); }
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    virtual bool isTargetLost();
    bool isBeyondLostDistance() const;

    // static_param at offset 0x38
    const int* mLostTimer_s{};
    // static_param at offset 0x40
    const int* mAddAwarenessRangeType_s{};
    // static_param at offset 0x48
    const float* mLostRange_s{};
    // dynamic_param at offset 0x50
    sead::Vector3f* mTargetPos_d{};
    f32 mLostRangeOffset = 0.0f;
    act::RandomTimer mLostTimer;
};

}  // namespace uking::ai
