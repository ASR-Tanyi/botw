#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actModelBindInfo.h"

namespace uking::action {

class RideHorse : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(RideHorse, ksys::act::ai::Action)
public:
    explicit RideHorse(const InitArg& arg);
    ~RideHorse() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message* message) override;
    // 0x000000710023a4c8
    void releaseHorseRideFlag();

protected:
    void calc_() override;

    // static_param at offset 0x20
    const float* mJumpHeightOffset_s{};
    // static_param at offset 0x28
    const float* mMaxSpeed_s{};
    // static_param at offset 0x30
    const float* mFarRotSpeed_s{};
    // static_param at offset 0x38
    const float* mNearRotSpeed_s{};
    // static_param at offset 0x40
    const float* mRideRotSpeed_s{};
    // static_param at offset 0x48
    const float* mLoopASInterpolateTime_s{};
    // static_param at offset 0x50
    const sead::Vector3f* mPredictedRidePosOffset_s{};
    // static_param at offset 0x58
    const sead::Vector3f* mPreRideSklRootOffset_s{};
    // dynamic_param at offset 0x60
    ksys::act::BaseProcLink* mTargetActor_d{};
    s32 mState = 0;
    sead::Matrix33f mRotMtx;
    ksys::act::ModelBindInfo mModelBindInfo;
    sead::Matrix34f _130;
    sead::Vector3f _160;
    f32 _16c = 1.0f;
    f32 _170 = 0;
    f32 _174 = 0;
    f32 _178 = 0;
    f32 _17c = 0;
    bool _180 = false;
};

}  // namespace uking::action
