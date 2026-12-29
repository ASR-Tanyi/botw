#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class LynelTackleMove : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(LynelTackleMove, ksys::act::ai::Ai)
public:
    explicit LynelTackleMove(const InitArg& arg);
    ~LynelTackleMove() override;

    bool isFailed() const override;
    bool isFinished() const override;
    bool isChangeable() const override;
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message* message) override;
    // 0x000000710049b8f0
    void enablePlayerAndRagdollContact();
    // 0x000000710049bec4
    void disablePlayerAndRagdollContact();

protected:
    // static_param at offset 0x38
    const float* mThroughDist_s{};
    // static_param at offset 0x40
    const float* mCloseEndAngle_s{};
    // static_param at offset 0x48
    const float* mCloseEndDist_s{};
    // dynamic_param at offset 0x50
    sead::Vector3f* mTargetPos_d{};
    ksys::Timer mTimer;
};

}  // namespace uking::ai
