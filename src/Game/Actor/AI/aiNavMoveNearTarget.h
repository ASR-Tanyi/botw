#pragma once

#include "Game/Actor/AI/aiNavMoveTarget.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class NavMoveNearTarget : public NavMoveTarget {
    SEAD_RTTI_OVERRIDE(NavMoveNearTarget, NavMoveTarget)
public:
    explicit NavMoveNearTarget(const InitArg& arg);
    ~NavMoveNearTarget() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    const sead::Vector3f& getTargetPos() override { return mTargetPos; }
    void updateTargetPos(sead::Vector3f* pos) override;
    /// @return false if the actor cannot move on the nav mesh.
    virtual bool getApproachDistance(f32* distance);

    // static_param at offset 0x380
    const float* mTargetVMax_s{};
    // static_param at offset 0x388
    const float* mTargetVMin_s{};
    sead::Vector3f mTargetPos;
};

}  // namespace uking::ai
