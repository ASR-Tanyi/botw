#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Camera/Action/actionCameraAction.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class CameraFinder : public CameraAction {
    SEAD_RTTI_OVERRIDE(CameraFinder, CameraAction)
public:
    explicit CameraFinder(const InitArg& arg);

protected:
    void enterImpl_() override;
    void calcImpl_() override;
    void loadParamsImpl_() override;

    f32 _4c{};
    f32 _50{};
    sead::Vector3f _54{0, 0, 0};
    f32 _60;
    f32 _64;
    f32 _68;
    sead::Vector3f _6c;
    ksys::Timer mTimer;
    act::SineEaseTimer _88;
    // static_param at offset 0xa8
    const float* mLatMin_s{};
    // static_param at offset 0xb0
    const float* mLatMax_s{};
    // static_param at offset 0xb8
    const float* mLatOffset_s{};
    // static_param at offset 0xc0
    const float* mRadius_s{};
    // static_param at offset 0xc8
    const float* mOffsetY_s{};
    // static_param at offset 0xd0
    const float* mOffsetZ_s{};
    // static_param at offset 0xd8
    const float* mAtCus_s{};
    // static_param at offset 0xe0
    const float* mFovyMin_s{};
    // static_param at offset 0xe8
    const float* mFovyMax_s{};
    // static_param at offset 0xf0
    const float* mFovyCus_s{};
    // static_param at offset 0xf8
    const float* mGyroScaleWithFovyMin_s{};
    // static_param at offset 0x100
    const float* mGyroScaleWithFovyMax_s{};
    bool _108{};
    bool _109{};
};

}  // namespace uking::action
