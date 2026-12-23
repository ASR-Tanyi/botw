#pragma once

#include <math/seadMatrix.h>
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class TackleMove : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(TackleMove, ksys::act::ai::Action)
public:
    explicit TackleMove(const InitArg& arg);
    ~TackleMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    virtual void getTargetPos(sead::Vector3f* pos) { pos->e = mTargetPos_d->e; }
    virtual void onReachTarget() { setFailed(); }
    virtual f32 getTargetSpeed() { return *mSpeed_s; }
    virtual f32 getSpeedChaseRatio() { return 0.2f; }

    // static_param at offset 0x20
    const int* mWeaponIdx_s{};
    // static_param at offset 0x28
    const float* mSpeed_s{};
    // static_param at offset 0x30
    const float* mRotSpd_s{};
    // static_param at offset 0x38
    const float* mFailAngle_s{};
    // static_param at offset 0x40
    const float* mBaseRotRatio_s{};
    // static_param at offset 0x48
    const float* mFinRadius_s{};
    // dynamic_param at offset 0x50
    sead::Vector3f* mTargetPos_d{};
    f32 _58 = 0;
    f32 _5c = 0;
    f32 _60 = 0;
    sead::Matrix33f mRotMtx;
};

}  // namespace uking::action
