#pragma once

#include <math/seadVector.h>
#include "Game/Actor/actTimer.h"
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
    bool isChangeable() const override;
    void calc_() override;

protected:
    void changeToCirclingMove();
    sead::Vector3f calcNextCirclingTargetPos();
    sead::Vector3f calcCirclingPos(f32 angle, const sead::Vector3f& pos,
                                   const sead::Vector3f& target_pos);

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
    ksys::Timer mRange{0, 0, 0};
    act::RandomTimer mTurnTimer;
};

}  // namespace uking::ai
