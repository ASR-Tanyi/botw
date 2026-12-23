#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Camera/Action/actionCameraAction.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraAiming : public CameraAction {
    SEAD_RTTI_OVERRIDE(CameraAiming, CameraAction)
public:
    explicit CameraAiming(const InitArg& arg);

protected:
    void enterImpl_() override;
    void calcImpl_() override;
    void leaveImpl_() override;
    void loadParamsImpl_() override;

    f32 _4c{};
    f32 _50{};
    sead::Vector3f _54 = sead::Vector3f::zero;
    sead::Vector3f _60 = sead::Vector3f::zero;
    f32 _6c{};
    f32 _70{};
    GyroAimOrientation _74;
    f32 _150 = act::normalizeAngleDeg(0.0f);
    f32 _154 = act::normalizeAngleDeg(0.0f);
    f32 _158 = act::normalizeAngleDeg(0.0f);
    f32 _15c = act::normalizeAngleDeg(0.0f);
    s32 _160{};
    s32 _164{};
    f32 _168{};
    s32 _16c{};
    sead::Vector3f _170 = sead::Vector3f::zero;
    sead::Vector3f _17c = sead::Vector3f::zero;
    f32 _188 = 0.6f;
    f32 _18c = 0.9f;
    f32 _190 = 0.4f;
    f32 _194 = 0.9f;
    f32 _198{};
    f32 _19c{};
    f32 _1a0{};
    f32 _1a4{};
    act::SineEaseTimer _1a8;
    f32 _1c8 = act::normalizeAngleDeg(0.0f);
    // static_param at offset 0x1d0
    const float* mLatMin_s{};
    // static_param at offset 0x1d8
    const float* mLatMax_s{};
    // static_param at offset 0x1e0
    const float* mLatOffset_s{};
    // static_param at offset 0x1e8
    const float* mLatStickScale_s{};
    // static_param at offset 0x1f0
    const float* mLngStickScale_s{};
    // static_param at offset 0x1f8
    const float* mLatGyroScale_s{};
    // static_param at offset 0x200
    const float* mLngGyroScale_s{};
    // static_param at offset 0x208
    const float* mRadiusMin_s{};
    // static_param at offset 0x210
    const float* mRadiusMax_s{};
    // static_param at offset 0x218
    const float* mRadiusMinLat_s{};
    // static_param at offset 0x220
    const float* mRadiusMaxLat_s{};
    // static_param at offset 0x228
    const float* mRadiusCus_s{};
    // static_param at offset 0x230
    const float* mSideOffset_s{};
    // static_param at offset 0x238
    const sead::Vector3f* mWorldBaseOffset_s{};
    // static_param at offset 0x240
    const float* mOffsetZ_s{};
    // static_param at offset 0x248
    const float* mOffsetZMin_s{};
    // static_param at offset 0x250
    const float* mOffsetZMax_s{};
    // static_param at offset 0x258
    const float* mAtCus_s{};
    // static_param at offset 0x260
    const float* mFovy_s{};
    // static_param at offset 0x268
    const int* mGyro_s{};
    // static_param at offset 0x270
    const int* mConnectType_s{};
    // static_param at offset 0x278
    const float* mConnect_s{};
    f32 _280{};
    f32 _284{};
    u8 _288 = 2;
    u8 _289 = 2;
    u8 _28a = 2;
    bool _28b{};
};

}  // namespace uking::action
