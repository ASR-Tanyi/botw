#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Camera/Action/actionCameraAction.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::action {

class CameraLockOnAimingAt : public CameraAction {
    SEAD_RTTI_OVERRIDE(CameraLockOnAimingAt, CameraAction)
public:
    explicit CameraLockOnAimingAt(const InitArg& arg);

protected:
    void enterImpl_() override;
    void calcImpl_() override;
    void loadParamsImpl_() override;

    GyroAimOrientation _4c;
    ksys::act::BaseProcLink _128;
    sead::Vector3f _138 = sead::Vector3f::zero;
    sead::Vector3f _144 = sead::Vector3f::zero;
    sead::Vector3f _150 = sead::Vector3f::zero;
    f32 _15c{};
    f32 _160{};
    f32 _164{};
    f32 _168{};
    sead::Vector3f _16c = sead::Vector3f::zero;
    f32 _178{};
    f32 _17c{};
    f32 _180{};
    f32 _184{};
    f32 _188{};
    f32 _18c{};
    f32 _190{};
    f32 _194{};
    f32 _198{};
    f32 _19c{};
    sead::Vector3f _1a0 = sead::Vector3f::zero;
    sead::Vector3f _1ac = sead::Vector3f::zero;
    f32 _1b8{};
    f32 _1bc{};
    act::SineEaseTimer _1c0;
    // static_param at offset 0x1e0
    const float* mLatMin_s{};
    // static_param at offset 0x1e8
    const float* mLatMax_s{};
    // static_param at offset 0x1f0
    const float* mInputRangeNearDist_s{};
    // static_param at offset 0x1f8
    const float* mLatInputRange_s{};
    // static_param at offset 0x200
    const float* mLngInputRange_s{};
    // static_param at offset 0x208
    const float* mInputRangeFarDist_s{};
    // static_param at offset 0x210
    const float* mLatInputRangeFar_s{};
    // static_param at offset 0x218
    const float* mLngInputRangeFar_s{};
    // static_param at offset 0x220
    const float* mRadius_s{};
    // static_param at offset 0x228
    const float* mOffsetX_s{};
    // static_param at offset 0x230
    const float* mOffsetY_s{};
    // static_param at offset 0x238
    const float* mFovy_s{};
    // static_param at offset 0x240
    const int* mGyro_s{};
};

}  // namespace uking::action
