#pragma once

#include <math/seadMatrix.h>
#include "Game/Actor/Camera/Action/actionCameraEventTalkManualCtrlBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraEventTalkManualCtrlRet : public CameraEventTalkManualCtrlBase {
    SEAD_RTTI_OVERRIDE(CameraEventTalkManualCtrlRet, CameraEventTalkManualCtrlBase)
public:
    explicit CameraEventTalkManualCtrlRet(const InitArg& arg);

protected:
    void loadEventParamsImpl_() override;
    void calcCurrentLat(f32* lat) override;
    void calcCurrentLng(f32* lng) override;
    void onParamsUpdatedMaybe() override;
    bool shouldFinish() override;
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
    f32 getCount() override;
    f32 getConnect() override;
    bool isNoConnect() override;

    f32 _ac;
    sead::Matrix34f _c8;
    // static_param at offset 0xf8
    const int* mSavePoint_s{};
    // static_param at offset 0x100
    const float* mLatMin_s{};
    // static_param at offset 0x108
    const float* mLatMax_s{};
    // static_param at offset 0x110
    const float* mLatStickScale_s{};
    // static_param at offset 0x118
    const float* mLngStickScale_s{};
    // static_param at offset 0x120
    const float* mDistanceMin_s{};
    // static_param at offset 0x128
    const float* mDistanceMax_s{};
    // static_param at offset 0x130
    const float* mRadiusNear_s{};
    // static_param at offset 0x138
    const float* mRadiusFar_s{};
    // static_param at offset 0x140
    const float* mFovyNear_s{};
    // static_param at offset 0x148
    const float* mFovyFar_s{};
    // static_param at offset 0x150
    const float* mConnect_s{};
    // dynamic_param at offset 0x158
    float* mCount_d{};
    // dynamic_param at offset 0x160
    bool* mReturn_d{};
    // dynamic_param at offset 0x168
    bool* mNoConnect_d{};
    s32 _170{};
};

}  // namespace uking::action
