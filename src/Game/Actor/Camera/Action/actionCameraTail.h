#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include "Game/Actor/Camera/Action/actionCameraAction.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraTail : public CameraAction {
    SEAD_RTTI_OVERRIDE(CameraTail, CameraAction)
public:
    explicit CameraTail(const InitArg& arg);

protected:
    bool initImpl_(sead::Heap* heap) override;
    void enterImpl_() override;
    void calcImpl_() override;
    void loadParamsImpl_() override;

    sead::Vector3f _4c = sead::Vector3f::zero;
    sead::Vector3f _58 = sead::Vector3f::zero;
    sead::Vector3f _64 = sead::Vector3f::zero;
    f32 _70{};
    f32 _74{};
    f32 _78 = 6.0f;
    f32 _7c = 1.0f;
    s32 _80{};
    f32 _84{};
    f32 _88{};
    f32 _8c = 2.0f;
    f32 _90 = 0.5f;
    s32 _94{};
    sead::Vector3f _98 = sead::Vector3f::zero;
    sead::Vector3f _a4 = sead::Vector3f::zero;
    f32 _b0{};
    f32 _b4{};
    f32 _b8{};
    f32 _bc{};
    f32 _c0{};
    f32 _c4{};
    f32 _c8{};
    f32 _cc{};
    f32 _d0{};
    f32 _d4{};
    f32 _d8{};
    f32 _dc{};
    f32 _e0{};
    f32 _e4{};
    f32 _e8{};
    f32 _ec{};
    f32 _f0{};
    f32 _f4{};
    act::SineEaseTimer _f8;
    f32 _118 = 1.0f;
    f32 _11c = 1.0f;
    f32 _120{};
    f32 _124{};
    s32 _128{};
    f32 mTimer{};
    s32 _130{};
    sead::Matrix33f _134 = sead::Matrix33f::ident;
    f32 _158 = act::normalizeAngleDeg(0.0f);
    // static_param at offset 0x160
    const float* mLatMin_s{};
    // static_param at offset 0x168
    const float* mLatMax_s{};
    // static_param at offset 0x170
    const float* mRadius_s{};
    // static_param at offset 0x178
    const float* mRadiusDolly_s{};
    // static_param at offset 0x180
    const float* mOffsetYMin_s{};
    // static_param at offset 0x188
    const float* mOffsetYMax_s{};
    // static_param at offset 0x190
    const float* mFovy_s{};
    // static_param at offset 0x198
    const float* mDstAngle_s{};
    // static_param at offset 0x1a0
    const float* mPanSpeedParam_s{};
    s32 _1a8{};
    s32 _1ac{};
    // static_param at offset 0x1b0
    const float* mStartInterpolateParam_s{};
    // static_param at offset 0x1b8
    const float* mResetInterpolateParam_s{};
    // static_param at offset 0x1c0
    const float* mTargetSpeedMax_s{};
    f32 _1c8 = 1.0f;
    bool _1cc{};
    u8 _1cd = 2;
};

}  // namespace uking::action
