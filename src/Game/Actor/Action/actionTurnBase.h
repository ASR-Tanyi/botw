#pragma once

#include <math/seadMatrix.h>
#include "Game/Actor/Action/actionActionEx.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class TurnBase : public ActionEx {
    SEAD_RTTI_OVERRIDE(TurnBase, ActionEx)
public:
    explicit TurnBase(const InitArg& arg);

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    virtual void applyPosReduceRatio(f32 ratio);
    virtual void getUpDir(sead::Vector3f* dir);
    virtual void getFrontDir(sead::Vector3f* dir);
    virtual void adjustTargetDir(sead::Vector3f* dir);
    virtual bool canFinish() { return true; }

    // static_param at offset 0x20
    const float* mRotSpd_s{};
    // static_param at offset 0x28
    const float* mFinRotate_s{};
    // static_param at offset 0x30
    const float* mPosReduceRatio_s{};
    // static_param at offset 0x38
    const float* mBaseRotRatio_s{};
    // static_param at offset 0x40
    const bool* mIsFollowGround_s{};
    // static_param at offset 0x48
    const float* mRotMinSpeedRatio_s{};
    // static_param at offset 0x50
    const bool* mIsChangeable_s{};
    // dynamic_param at offset 0x58
    sead::Vector3f* mTargetPos_d{};
    ksys::VFRValue mRotSpeed;
    sead::Matrix33f mRotMtx;
};

}  // namespace uking::action
