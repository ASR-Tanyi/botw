#pragma once

#include <math/seadMatrix.h>
#include "Game/Actor/Camera/Action/actionCameraEventTalkManualCtrlBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraEventTalkManualCtrl : public CameraEventTalkManualCtrlBase {
    SEAD_RTTI_OVERRIDE(CameraEventTalkManualCtrl, CameraEventTalkManualCtrlBase)
public:
    explicit CameraEventTalkManualCtrl(const InitArg& arg);

protected:
    void loadEventParamsImpl_() override;
    f32 getLatMin() override;
    f32 getLatMax() override;
    f32 getLatStickScale() override;
    f32 getLngStickScale() override;
    f32 getDistanceMin() override;
    f32 getDistanceMax() override;
    f32 getRadiusNear() override;
    f32 getRadiusFar() override;
    f32 getFovyNear() override;
    f32 getFovyFar() override;
    f32 getConnect() override;
    bool isNoConnect() override;

    sead::Matrix34f _c8;
    // static_param at offset 0xf8
    const float* mLatMin_s{};
    // static_param at offset 0x100
    const float* mLatMax_s{};
    // static_param at offset 0x108
    const float* mLatStickScale_s{};
    // static_param at offset 0x110
    const float* mLngStickScale_s{};
    // static_param at offset 0x118
    const float* mDistanceMin_s{};
    // static_param at offset 0x120
    const float* mDistanceMax_s{};
    // static_param at offset 0x128
    const float* mRadiusNear_s{};
    // static_param at offset 0x130
    const float* mRadiusFar_s{};
    // static_param at offset 0x138
    const float* mFovyNear_s{};
    // static_param at offset 0x140
    const float* mFovyFar_s{};
    // static_param at offset 0x148
    const float* mConnect_s{};
    // dynamic_param at offset 0x150
    bool* mNoConnect_d{};
};

}  // namespace uking::action
