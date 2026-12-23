#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Camera/Action/actionCameraAction.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraChase : public CameraAction {
    SEAD_RTTI_OVERRIDE(CameraChase, CameraAction)
public:
    explicit CameraChase(const InitArg& arg);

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
    sead::Vector3f _b8 = sead::Vector3f::zero;
    f32 _c4{};
    s32 _c8{};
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
    f32 _114{};
    f32 _118{};
    f32 _11c = 1.0f;
    f32 _120 = 1.0f;
    f32 _124 = 1.0f;
    f32 _128{};
    f32 _12c{};
    f32 _130{};
    f32 _134 = 1.0f;
    f32 _138{};
    f32 _13c{};
    f32 _140 = 1.0f;
    f32 _144 = 10.0f;
    f32 _148{};
    f32 _14c{};
    f32 _150{};
    f32 _154{};
    sead::Vector3f _158{1, 1, 0};
    // static_param at offset 0x168
    const float* mLatMin_s{};
    // static_param at offset 0x170
    const float* mLatMax_s{};
    // static_param at offset 0x178
    const float* mLatLimitMin_s{};
    // static_param at offset 0x180
    const float* mLatLimitMax_s{};
    // static_param at offset 0x188
    const float* mLatMinWidth_s{};
    // static_param at offset 0x190
    const float* mLatMaxWidth_s{};
    // static_param at offset 0x198
    const float* mLatMinWeight_s{};
    // static_param at offset 0x1a0
    const float* mLatMaxWeight_s{};
    // static_param at offset 0x1a8
    const float* mLat_s{};
    // static_param at offset 0x1b0
    const float* mLngCus_s{};
    // static_param at offset 0x1b8
    const float* mLngCusSpeedEffect_s{};
    // static_param at offset 0x1c0
    const float* mLatStickScale_s{};
    // static_param at offset 0x1c8
    const float* mLngStickScale_s{};
    // static_param at offset 0x1d0
    const float* mRadiusMin_s{};
    // static_param at offset 0x1d8
    const float* mRadiusMax_s{};
    // static_param at offset 0x1e0
    const float* mRadiusMinWidth_s{};
    // static_param at offset 0x1e8
    const float* mRadiusMaxWidth_s{};
    // static_param at offset 0x1f0
    const float* mRadiusMinWeight_s{};
    // static_param at offset 0x1f8
    const float* mRadiusMaxWeight_s{};
    // static_param at offset 0x200
    const float* mRadius_s{};
    // static_param at offset 0x208
    const float* mAtMoveOffset_s{};
    // static_param at offset 0x210
    const float* mOffsetYMin_s{};
    // static_param at offset 0x218
    const float* mOffsetYMax_s{};
    // static_param at offset 0x220
    const float* mOffsetYMinWidth_s{};
    // static_param at offset 0x228
    const float* mOffsetYMaxWidth_s{};
    // static_param at offset 0x230
    const float* mOffsetYMinWeight_s{};
    // static_param at offset 0x238
    const float* mOffsetYMaxWeight_s{};
    // static_param at offset 0x240
    const float* mAtHCusMin_s{};
    // static_param at offset 0x248
    const float* mAtHCusMax_s{};
    // static_param at offset 0x250
    const float* mAtVCusMin_s{};
    // static_param at offset 0x258
    const float* mAtVCusMax_s{};
    // static_param at offset 0x260
    const float* mFovy_s{};
    // static_param at offset 0x268
    const float* mConnect_s{};
    // static_param at offset 0x270
    const float* mConnectItem_s{};
    // static_param at offset 0x278
    const float* mConnectIndoor_s{};
    // static_param at offset 0x280
    const bool* mBgCheckToAt_s{};
    // static_param at offset 0x288
    const int* mProcMode_s{};
    // static_param at offset 0x290
    const int* mControlMode_s{};
    // static_param at offset 0x298
    const bool* mKeepManual_s{};
    f32 _2a0{};
    f32 _2a4{};
    f32 _2a8{};
    f32 _2ac{};
    f32 _2b0{};
    f32 _2b4{};
    bool _2b8{};
    bool _2b9{};
    u8 _2ba = 2;
    u8 _2bb = 5;
    u8 _2bc = 5;
    u8 _2bd = 3;
    bool _2be{};
};

}  // namespace uking::action
