#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class JumpTo : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(JumpTo, ksys::act::ai::Action)
public:
    explicit JumpTo(const InitArg& arg);
    ~JumpTo() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    virtual void playStartAS() = 0;
    virtual void playJumpingAS() = 0;
    virtual void playEndAS() = 0;
    virtual bool hasStartAS() const;
    virtual bool hasJumpingAS() const;
    virtual bool hasEndAS() const;
    virtual void updateMoveVelocity();
    virtual void rotateToJumpDir();
    virtual void applyPosReduceRatio();
    virtual void applyRotReduceRatio();
    virtual void startJump();
    virtual void onLand();
    virtual const sead::Vector3f& getTargetPosOffset() const;
    bool isWaterDepthOverParam() const;

    // static_param at offset 0x20
    const float* mMaxSpeed_s{};
    // static_param at offset 0x28
    const float* mJumpHeight_s{};
    // static_param at offset 0x30
    const float* mJumpGravity_s{};
    // static_param at offset 0x38
    const float* mPosReduceRatioOnGround_s{};
    // static_param at offset 0x40
    const float* mRotReduceRatioOnGround_s{};
    // static_param at offset 0x48
    const float* mInWaterDepth_s{};
    // dynamic_param at offset 0x50
    sead::Vector3f* mTargetPos_d{};
    ksys::VFRValue mMoveSpeed{0.0f};
    sead::Matrix33f mRotMtx;
    sead::Vector3f mMoveDir{0, 0, 0};
    f32 mPrevGravity{};
    s32 _98 = -1;
};

}  // namespace uking::action
