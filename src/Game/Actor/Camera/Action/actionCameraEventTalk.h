#pragma once

#include "Game/Actor/Camera/Action/actionCameraEvent.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraEventTalk : public CameraEvent {
    SEAD_RTTI_OVERRIDE(CameraEventTalk, CameraEvent)
public:
    explicit CameraEventTalk(const InitArg& arg);

protected:
    s64 isTalkCamera() override;
    s32 getSoundListenerMode() override { return 0; }
    void enterEventImpl_() override;
    void calcEventImpl_() override;
    void loadEventParamsImpl_() override;

    f32 _4c;
    f32 _50;
    f32 _54;
    act::PolarCoord _58;
    f32 _64{};
    f32 _68{};
    f32 _6c{};
    act::SineEaseTimer _70;
    f32 mTimer{};
    // static_param at offset 0x98
    const float* mDistanceMin_s{};
    // static_param at offset 0xa0
    const float* mDistanceMax_s{};
    // static_param at offset 0xa8
    const float* mRadiusNear_s{};
    // static_param at offset 0xb0
    const float* mRadiusFar_s{};
    // static_param at offset 0xb8
    const float* mLngNear_s{};
    // static_param at offset 0xc0
    const float* mLngFar_s{};
    // static_param at offset 0xc8
    const float* mLngRandom_s{};
    // static_param at offset 0xd0
    const float* mLatNear_s{};
    // static_param at offset 0xd8
    const float* mLatFar_s{};
    // static_param at offset 0xe0
    const float* mFovyNear_s{};
    // static_param at offset 0xe8
    const float* mFovyFar_s{};
    // static_param at offset 0xf0
    const float* mElevationAngleEffect_s{};
    // dynamic_param at offset 0xf8
    float* mHeightOffset_d{};
    // static_param at offset 0x100
    const bool* mHideCheck_s{};
    // static_param at offset 0x108
    const bool* mLeftOnly_s{};
    // static_param at offset 0x110
    const bool* mRightOnly_s{};
    // dynamic_param at offset 0x118
    bool* mNoConnect_d{};
    bool _120 = true;
};

}  // namespace uking::action
