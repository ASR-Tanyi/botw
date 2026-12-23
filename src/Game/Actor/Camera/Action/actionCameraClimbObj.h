#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Camera/Action/actionCameraAction.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraClimbObj : public CameraAction {
    SEAD_RTTI_OVERRIDE(CameraClimbObj, CameraAction)
public:
    explicit CameraClimbObj(const InitArg& arg);

protected:
    bool initImpl_(sead::Heap* heap) override;
    void enterImpl_() override;
    void calcImpl_() override;
    void leaveImpl_() override;
    void loadParamsImpl_() override;

    sead::Vector3f _4c = sead::Vector3f::zero;
    sead::Vector3f _58 = sead::Vector3f::zero;
    f32 _64{};
    sead::Vector3f _68 = sead::Vector3f::zero;
    sead::Vector3f _74 = sead::Vector3f::zero;
    act::PolarCoord _80;
    f32 _8c = act::normalizeAngleDeg(0.0f);
    f32 _90 = act::normalizeAngleDeg(0.0f);
    f32 _94{};
    f32 _98{};
    f32 _9c{};
    f32 _a0{};
    act::SineEaseTimer _a8;
    f32 _c8 = act::normalizeAngleDeg(0.0f);
    // static_param at offset 0xd0
    const float* mLat_s{};
    // static_param at offset 0xd8
    const float* mLatMin_s{};
    // static_param at offset 0xe0
    const float* mLatMax_s{};
    // static_param at offset 0xe8
    const float* mLatStickScale_s{};
    // static_param at offset 0xf0
    const float* mLngStickScale_s{};
    // static_param at offset 0xf8
    const float* mRadius_s{};
    // static_param at offset 0x100
    const float* mOffsetY_s{};
    // static_param at offset 0x108
    const float* mFovy_s{};
    f32 _110{};
    f32 _114{};
    f32 _118{};
    f32 _11c{};
    f32 _120{};
    bool _124{};
    u8 _125 = 3;
};

}  // namespace uking::action
