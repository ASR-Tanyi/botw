#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class MoveAroundTarget : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(MoveAroundTarget, ksys::act::ai::Ai)
public:
    explicit MoveAroundTarget(const InitArg& arg);
    ~MoveAroundTarget() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    // static_param at offset 0x38
    const int* mTurnTimeBase_s{};
    // static_param at offset 0x40
    const int* mTurnTimeRand_s{};
    // static_param at offset 0x48
    const float* mStartRange_s{};
    // static_param at offset 0x50
    const float* mEndRange_s{};
    // static_param at offset 0x58
    const float* mChangeRangeRate_s{};
    // dynamic_param at offset 0x60
    sead::Vector3f* mTargetPos_d{};
    ksys::Timer _68;
    sead::Vector3f mMovePos;
    f32 mRange = 0.0f;
    f32 _84 = 0.0f;
    f32 mChangeRangeRate = 0.0f;
    f32 mTurnTimer = 0.0f;
    s32 mTurnTimerMin = 0;
    s32 mTurnTimerMax = 0;
};

}  // namespace uking::ai
