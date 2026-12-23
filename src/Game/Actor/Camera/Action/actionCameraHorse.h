#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Camera/Action/actionCameraAction.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraHorse : public CameraAction {
    SEAD_RTTI_OVERRIDE(CameraHorse, CameraAction)
public:
    explicit CameraHorse(const InitArg& arg);

protected:
    void enterImpl_() override;
    void calcImpl_() override;
    void loadParamsImpl_() override;

    f32 mTimer{};
    f32 _50 = 0.5f;
    f32 _54{};
    s32 _58{};
    act::PolarCoord _5c;
    f32 _68{};
    f32 _6c;
    f32 _70;
    f32 _74;
    sead::Vector3f _78 = sead::Vector3f::zero;
    s32 _84{};
    s32 _88{};
    f32 _8c{};
    sead::Vector3f _90 = sead::Vector3f::zero;
    f32 _9c{};
    f32 _a0{};
    f32 _a4{};
    f32 _a8{};
    f32 _ac{};
    f32 _b0{};
    f32 _b4{};
    f32 _b8{};
    f32 _bc{};
    sead::Vector3f _c0 = sead::Vector3f::zero;
    sead::Vector3f _cc = sead::Vector3f::zero;
    f32 _d8{};
    f32 _dc{};
    f32 _e0{};
    f32 _e4{};
    f32 _e8{};
    s32 _ec{};
    sead::Vector3f _f0{0, 0, 0};
    f32 _fc{};
    f32 _100{};
    s32 _104{};
    void* _108{};
    act::SineEaseTimer _110;
    f32 _130{};
    s32 _134{};
    s32 _138{};
    s32 _13c{};
    s32 _140{};
    // static_param at offset 0x148
    const float* mLatSlow_s{};
    // static_param at offset 0x150
    const float* mLatFast_s{};
    // static_param at offset 0x158
    const float* mLatCus_s{};
    // static_param at offset 0x160
    const float* mLatMin_s{};
    // static_param at offset 0x168
    const float* mLatMax_s{};
    // static_param at offset 0x170
    const float* mLngCusSlow_s{};
    // static_param at offset 0x178
    const float* mLngCusFast_s{};
    // static_param at offset 0x180
    const float* mLngCusParallel_s{};
    // static_param at offset 0x188
    const float* mLngCusVertical_s{};
    // static_param at offset 0x190
    const float* mRadiusSlow_s{};
    // static_param at offset 0x198
    const float* mRadiusFast_s{};
    // static_param at offset 0x1a0
    const float* mRadiusCus_s{};
    // static_param at offset 0x1a8
    const float* mSideOffsetSlow_s{};
    // static_param at offset 0x1b0
    const float* mSideOffsetFast_s{};
    // static_param at offset 0x1b8
    const float* mSideOffsetCus_s{};
    // static_param at offset 0x1c0
    const float* mOffsetYMin_s{};
    // static_param at offset 0x1c8
    const float* mOffsetYMax_s{};
    // static_param at offset 0x1d0
    const float* mAtHCusSlow_s{};
    // static_param at offset 0x1d8
    const float* mAtHCusFast_s{};
    // static_param at offset 0x1e0
    const float* mAtVCusSlow_s{};
    // static_param at offset 0x1e8
    const float* mAtVCusFast_s{};
    // static_param at offset 0x1f0
    const float* mFovySlow_s{};
    // static_param at offset 0x1f8
    const float* mFovyFast_s{};
    // static_param at offset 0x200
    const float* mFovyCus_s{};
    // static_param at offset 0x208
    const float* mStartCus_s{};
    // static_param at offset 0x210
    const float* mSpeedMin_s{};
    // static_param at offset 0x218
    const float* mSpeedMax_s{};
    // static_param at offset 0x220
    const float* mHandlingRateCoefficient_s{};
    // static_param at offset 0x228
    const float* mHandlingRateReturnSpeed_s{};
    // static_param at offset 0x230
    const float* mSideOffsetCusNoInput_s{};
    f32 _238{};
    f32 _23c{};
    f32 _240{};
    f32 _244{};
    f32 _248{};
    f32 _24c{};
    f32 _250{};
    f32 _254{};
    f32 _258 = 1.0f;
    f32 _25c = 0.01f;
    bool _260{};
    bool _261{};
    bool _262{};
    u8 _263 = 4;
};

}  // namespace uking::action
