#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include "Game/Actor/Action/actionActionEx.h"
#include "Game/Actor/Damage/actDamageCallbacks.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class BackStepToTarget : public ActionEx {
    SEAD_RTTI_OVERRIDE(BackStepToTarget, ActionEx)
public:
    explicit BackStepToTarget(const InitArg& arg);

    bool isChangeable() const override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    virtual void rotateToTarget();
    virtual void getDirToTarget(sead::Vector3f* dir, const sead::Vector3f& normal) const;
    virtual void playStartAS() = 0;
    virtual void playLoopAS() = 0;
    virtual void playPreLandAS() = 0;
    virtual void playEndAS() = 0;
    virtual void updateMoveVelocity();
    virtual void applyStopSpeedRatio();
    virtual void applyStopRotSpeedRatio();
    virtual void calcJumpVelocity(f32* speed, sead::Vector3f* dir) const = 0;
    virtual f32 getJumpHeight() const;
    bool isNearGroundWhileFalling() const;
    void startJump();

    // static_param at offset 0x20
    const float* mStopSpeedRatio_s{};
    // static_param at offset 0x28
    const float* mStopRotSpeedRatio_s{};
    // static_param at offset 0x30
    const float* mJumpGravity_s{};
    // static_param at offset 0x38
    const float* mJumpHeight_s{};
    // static_param at offset 0x40
    const float* mRotRatio_s{};
    // static_param at offset 0x48
    const bool* mCheckRotEvent_s{};
    // dynamic_param at offset 0x50
    sead::Vector3f* mTargetPos_d{};
    f32 _58{};
    sead::Matrix33f _5c;
    act::IgnoreSmallHitDamageCallback _80;
    sead::Vector3f _a8{0, 0, 0};
    f32 _b4{};
    f32 _b8{};
    s8 _bc = -1;
};

}  // namespace uking::action
