#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Camera/Action/actionCameraAction.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraWaterRemainsHowling : public CameraAction {
    SEAD_RTTI_OVERRIDE(CameraWaterRemainsHowling, CameraAction)
public:
    explicit CameraWaterRemainsHowling(const InitArg& arg);

protected:
    void enterImpl_() override;
    void calcImpl_() override;
    void loadParamsImpl_() override;

    f32 _4c = act::normalizeAngleDeg(0.0f);
    f32 _50 = act::normalizeAngleDeg(0.0f);
    f32 _54 = 1.0f;
    sead::Vector3f _58 = sead::Vector3f::zero;
    sead::Vector3f _64 = sead::Vector3f::zero;
    f32 _70 = act::normalizeAngleDeg(0.0f);
    f32 _74 = act::normalizeAngleDeg(0.0f);
    f32 _78{};
    sead::Vector3f _7c = sead::Vector3f::zero;
    sead::Vector3f _88 = sead::Vector3f::zero;
    f32 _94{};
    f32 _98{};
    act::SineEaseTimer _a0;
    // static_param at offset 0xc0
    const float* mRadius_s{};
    // static_param at offset 0xc8
    const float* mRadiusFromPlayer_s{};
    // static_param at offset 0xd0
    const float* mAtY_s{};
    // static_param at offset 0xd8
    const float* mAtOffsetZ_s{};
    // static_param at offset 0xe0
    const float* mWaterAvoid4At_s{};
    // static_param at offset 0xe8
    const float* mWaterAvoid4CameraPos_s{};
    // static_param at offset 0xf0
    const float* mFovy_s{};
    // static_param at offset 0xf8
    const float* mConnect_s{};
    f32 _100{};
    f32 _104{};
    f32 _108{};
    f32 _10c{};
    bool _110{};
};

}  // namespace uking::action
