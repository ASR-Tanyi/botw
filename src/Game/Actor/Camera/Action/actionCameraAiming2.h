#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Camera/Action/actionCameraAction.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraAiming2 : public CameraAction {
    SEAD_RTTI_OVERRIDE(CameraAiming2, CameraAction)
public:
    explicit CameraAiming2(const InitArg& arg);

protected:
    void enterImpl_() override;
    void calcImpl_() override;
    void leaveImpl_() override;
    void loadParamsImpl_() override;

    f32 _4c{};
    f32 _50{};
    f32 _54{};
    f32 _58{};
    sead::Vector3f _5c = sead::Vector3f::zero;
    sead::Vector3f _68 = sead::Vector3f::zero;
    f32 _74{};
    f32 _78{};
    GyroAimOrientation _7c;
    f32 _158 = act::normalizeAngleDeg(0.0f);
    f32 _15c = act::normalizeAngleDeg(0.0f);
    f32 _160 = 0.6f;
    f32 _164 = 0.9f;
    f32 _168 = 0.4f;
    f32 _16c = 0.9f;
    f32 _170{};
    f32 _174{};
    f32 _178{};
    f32 _17c{};
    act::SineEaseTimer _180;
    f32 _1a0 = act::normalizeAngleDeg(0.0f);
    // static_param at offset 0x1a8
    const float* mLatMin_s{};
    // static_param at offset 0x1b0
    const float* mLatMax_s{};
    // static_param at offset 0x1b8
    const float* mLatMinWidth_s{};
    // static_param at offset 0x1c0
    const float* mLatMaxWidth_s{};
    // static_param at offset 0x1c8
    const float* mLatMinWeight_s{};
    // static_param at offset 0x1d0
    const float* mLatMaxWeight_s{};
    // static_param at offset 0x1d8
    const float* mLatStickScale_s{};
    // static_param at offset 0x1e0
    const float* mLngStickScale_s{};
    // static_param at offset 0x1e8
    const float* mLatGyroScale_s{};
    // static_param at offset 0x1f0
    const float* mLngGyroScale_s{};
    // static_param at offset 0x1f8
    const float* mRadiusMin_s{};
    // static_param at offset 0x200
    const float* mRadiusMax_s{};
    // static_param at offset 0x208
    const float* mRadiusMinWidth_s{};
    // static_param at offset 0x210
    const float* mRadiusMaxWidth_s{};
    // static_param at offset 0x218
    const float* mRadiusMinWeight_s{};
    // static_param at offset 0x220
    const float* mRadiusMaxWeight_s{};
    // static_param at offset 0x228
    const float* mSideOffset_s{};
    // static_param at offset 0x230
    const float* mOffsetYMin_s{};
    // static_param at offset 0x238
    const float* mOffsetYMax_s{};
    // static_param at offset 0x240
    const float* mOffsetYMinWidth_s{};
    // static_param at offset 0x248
    const float* mOffsetYMaxWidth_s{};
    // static_param at offset 0x250
    const float* mOffsetYMinWeight_s{};
    // static_param at offset 0x258
    const float* mOffsetYMaxWeight_s{};
    // static_param at offset 0x260
    const float* mFovy_s{};
    // static_param at offset 0x268
    const int* mGyro_s{};
    // static_param at offset 0x270
    const float* mConnect_s{};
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
    s32 _2a4{};
    u8 _2a8 = 2;
};

}  // namespace uking::action
