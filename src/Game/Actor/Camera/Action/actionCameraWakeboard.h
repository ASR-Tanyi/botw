#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Camera/Action/actionCameraAction.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraWakeboard : public CameraAction {
    SEAD_RTTI_OVERRIDE(CameraWakeboard, CameraAction)
public:
    explicit CameraWakeboard(const InitArg& arg);

protected:
    void enterImpl_() override;
    void calcImpl_() override;
    void loadParamsImpl_() override;

    act::SineEaseTimer _50;
    act::SineEaseTimer _70;
    f32 _90 = 1.0f;
    sead::Vector3f _94 = sead::Vector3f::zero;
    sead::Vector3f _a0 = sead::Vector3f::zero;
    sead::Vector3f _ac = sead::Vector3f::zero;
    s32 _b8{};
    f32 _bc{};
    f32 _c0{};
    f32 _c4{};
    f32 _c8{};
    s32 _cc{};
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
    f32 _f8{};
    f32 _fc{};
    f32 _100{};
    f32 _104{};
    f32 _108{};
    f32 _10c{};
    f32 _110{};
    f32 _114{};
    f32 _118{};
    // static_param at offset 0x120
    const float* mLatMin_s{};
    // static_param at offset 0x128
    const float* mLatLimitMin_s{};
    // static_param at offset 0x130
    const float* mLatMax_s{};
    // static_param at offset 0x138
    const float* mLatLimitMax_s{};
    // static_param at offset 0x140
    const float* mLatMinWidth_s{};
    // static_param at offset 0x148
    const float* mLatMaxWidth_s{};
    // static_param at offset 0x150
    const float* mLatMinWeight_s{};
    // static_param at offset 0x158
    const float* mLatMaxWeight_s{};
    // static_param at offset 0x160
    const float* mLat_s{};
    // static_param at offset 0x168
    const float* mLngCus_s{};
    // static_param at offset 0x170
    const float* mLngCusSpeedEffect_s{};
    // static_param at offset 0x178
    const float* mLatStickScale_s{};
    // static_param at offset 0x180
    const float* mLngStickScale_s{};
    // static_param at offset 0x188
    const float* mRadiusMin_s{};
    // static_param at offset 0x190
    const float* mRadiusMax_s{};
    // static_param at offset 0x198
    const float* mRadiusMinWidth_s{};
    // static_param at offset 0x1a0
    const float* mRadiusMaxWidth_s{};
    // static_param at offset 0x1a8
    const float* mRadiusMinWeight_s{};
    // static_param at offset 0x1b0
    const float* mRadiusMaxWeight_s{};
    // static_param at offset 0x1b8
    const float* mRadius_s{};
    // static_param at offset 0x1c0
    const float* mOffsetYBase_s{};
    // static_param at offset 0x1c8
    const float* mOffsetYMin_s{};
    // static_param at offset 0x1d0
    const float* mOffsetYMax_s{};
    // static_param at offset 0x1d8
    const float* mOffsetYMinWidth_s{};
    // static_param at offset 0x1e0
    const float* mOffsetYMaxWidth_s{};
    // static_param at offset 0x1e8
    const float* mOffsetYMinWeight_s{};
    // static_param at offset 0x1f0
    const float* mOffsetYMaxWeight_s{};
    // static_param at offset 0x1f8
    const float* mOffsetZ_s{};
    // static_param at offset 0x200
    const float* mSideOffset_s{};
    // static_param at offset 0x208
    const float* mSideOffsetCus_s{};
    // static_param at offset 0x210
    const float* mAtHCusNormal_s{};
    // static_param at offset 0x218
    const float* mAtHCusSpurt_s{};
    // static_param at offset 0x220
    const float* mAtVCusMin_s{};
    // static_param at offset 0x228
    const float* mAtVCusMax_s{};
    // static_param at offset 0x230
    const float* mFovyNormal_s{};
    // static_param at offset 0x238
    const float* mFovySpurt_s{};
    // static_param at offset 0x240
    const float* mFovyCusAccel_s{};
    // static_param at offset 0x248
    const float* mFovyCusDecel_s{};
    // static_param at offset 0x250
    const float* mAutoModeConnect_s{};
    f32 _258{};
    f32 _25c{};
    f32 _260{};
    f32 _264{};
    f32 _268{};
    f32 _26c{};
    f32 _270{};
    f32 _274{};
    f32 _278{};
    f32 _27c{};
    f32 _280{};
    f32 _284{};
    f32 _288{};
    f32 _28c{};
    f32 _290{};
    f32 _294{};
    f32 _298{};
    f32 _29c{};
    f32 _2a0{};
    f32 _2a4{};
    f32 _2a8{};
    f32 _2ac{};
    f32 _2b0{};
    f32 _2b4{};
    f32 _2b8{};
    f32 _2bc{};
    bool _2c0{};
    bool _2c1{};
    u8 _2c2 = 5;
};

}  // namespace uking::action
