#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Camera/Action/actionCameraAction.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraWaterfallClimb : public CameraAction {
    SEAD_RTTI_OVERRIDE(CameraWaterfallClimb, CameraAction)
public:
    explicit CameraWaterfallClimb(const InitArg& arg);

protected:
    void enterImpl_() override;
    void calcImpl_() override;
    void loadParamsImpl_() override;

    s32 _4c = 3;
    sead::Vector3f _50 = sead::Vector3f::zero;
    sead::Vector3f _5c = sead::Vector3f::zero;
    f32 _68 = act::normalizeAngleDeg(0.0f);
    f32 _6c = act::normalizeAngleDeg(0.0f);
    f32 _70{};
    f32 _74{};
    f32 _78{};
    f32 _7c{};
    f32 _80{};
    f32 _84{};
    f32 _88{};
    f32 _8c{};
    f32 _90{};
    s32 _94{};
    act::SineEaseTimer _98;
    // static_param at offset 0xb8
    const float* mLat_s{};
    // static_param at offset 0xc0
    const float* mLng_s{};
    // static_param at offset 0xc8
    const float* mRadius_s{};
    // static_param at offset 0xd0
    const float* mHeightAllowance_s{};
    // static_param at offset 0xd8
    const float* mManualHeightMin_s{};
    // static_param at offset 0xe0
    const float* mManualHeightMax_s{};
    // static_param at offset 0xe8
    const float* mOffsetY_s{};
    // static_param at offset 0xf0
    const float* mFovy_s{};
    f32 _f8{};
    f32 _fc{};
    f32 _100{};
    f32 _104{};
    f32 _108{};
    bool _10c{};
};

}  // namespace uking::action
