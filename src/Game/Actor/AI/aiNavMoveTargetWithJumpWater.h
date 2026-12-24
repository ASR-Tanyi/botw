#pragma once

#include "Game/Actor/AI/aiNavMoveTarget.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class NavMoveTargetWithJumpWater : public NavMoveTarget {
    SEAD_RTTI_OVERRIDE(NavMoveTargetWithJumpWater, NavMoveTarget)
public:
    explicit NavMoveTargetWithJumpWater(const InitArg& arg);
    ~NavMoveTargetWithJumpWater() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool isTargetReachable() override;

    bool shouldJump(const sead::Vector3f& pos);
    /// Calculates the position that will be reached after moving for a certain distance.
    void calcLookAheadPos(sead::Vector3f* pos, f32 distance);
    bool calcWaterDepth(f32* depth, const sead::Vector3f& pos);

    // static_param at offset 0x380
    const float* mJumpDist_s{};
    // static_param at offset 0x388
    const float* mInWaterDepth_s{};
    // static_param at offset 0x390
    const float* mWaterCheckDist_s{};
    // static_param at offset 0x398
    const bool* mIsCheckDamage_s{};
};

}  // namespace uking::ai
