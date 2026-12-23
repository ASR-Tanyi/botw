#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Camera/Action/actionCameraAction.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraShieldSurfing : public CameraAction {
    SEAD_RTTI_OVERRIDE(CameraShieldSurfing, CameraAction)
public:
    explicit CameraShieldSurfing(const InitArg& arg);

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
    f32 _f8{};
    f32 _fc{};
    f32 _100{};
    f32 _104{};
    f32 _108{};
    f32 _10c{};
    f32 _110{};
    // static_param at offset 0x118
    const float* mLatMin_s{};
    // static_param at offset 0x120
    const float* mLatLimitMin_s{};
    // static_param at offset 0x128
    const float* mLatMax_s{};
    // static_param at offset 0x130
    const float* mLatLimitMax_s{};
    // static_param at offset 0x138
    const float* mLatMinWidth_s{};
    // static_param at offset 0x140
    const float* mLatMaxWidth_s{};
    // static_param at offset 0x148
    const float* mLatMinWeight_s{};
    // static_param at offset 0x150
    const float* mLatMaxWeight_s{};
    // static_param at offset 0x158
    const float* mLat_s{};
    // static_param at offset 0x160
    const float* mLngCus_s{};
    // static_param at offset 0x168
    const float* mLngCusSpeedEffect_s{};
    // static_param at offset 0x170
    const float* mLatStickScale_s{};
    // static_param at offset 0x178
    const float* mLngStickScale_s{};
    // static_param at offset 0x180
    const float* mRadiusMin_s{};
    // static_param at offset 0x188
    const float* mRadiusMax_s{};
    // static_param at offset 0x190
    const float* mRadiusMinWidth_s{};
    // static_param at offset 0x198
    const float* mRadiusMaxWidth_s{};
    // static_param at offset 0x1a0
    const float* mRadiusMinWeight_s{};
    // static_param at offset 0x1a8
    const float* mRadiusMaxWeight_s{};
    // static_param at offset 0x1b0
    const float* mRadius_s{};
    // static_param at offset 0x1b8
    const float* mOffsetYMin_s{};
    // static_param at offset 0x1c0
    const float* mOffsetYMax_s{};
    // static_param at offset 0x1c8
    const float* mOffsetYMinWidth_s{};
    // static_param at offset 0x1d0
    const float* mOffsetYMaxWidth_s{};
    // static_param at offset 0x1d8
    const float* mOffsetYMinWeight_s{};
    // static_param at offset 0x1e0
    const float* mOffsetYMaxWeight_s{};
    // static_param at offset 0x1e8
    const float* mSideOffset_s{};
    // static_param at offset 0x1f0
    const float* mSideOffsetCus_s{};
    // static_param at offset 0x1f8
    const float* mSideOffsetRateCus_s{};
    // static_param at offset 0x200
    const float* mAtHCus_s{};
    // static_param at offset 0x208
    const float* mAtVCusMin_s{};
    // static_param at offset 0x210
    const float* mAtVCusMax_s{};
    // static_param at offset 0x218
    const float* mFovy_s{};
    // static_param at offset 0x220
    const float* mAutoModeConnect_s{};
    f32 _228{};
    f32 _22c{};
    f32 _230{};
    f32 _234{};
    f32 _238{};
    f32 _23c{};
    f32 _240{};
    f32 _244{};
    f32 _248{};
    f32 _24c{};
    f32 _250{};
    f32 _254{};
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
    bool _284{};
    bool _285{};
    u8 _286 = 6;
};

}  // namespace uking::action
