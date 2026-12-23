#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Camera/Action/actionCameraEvent.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::action {

class CameraEventTalkManualCtrlBase : public CameraEvent {
    SEAD_RTTI_OVERRIDE(CameraEventTalkManualCtrlBase, CameraEvent)
public:
    explicit CameraEventTalkManualCtrlBase(const InitArg& arg);

protected:
    s64 isTalkCamera() override;
    s32 getSoundListenerMode() override { return 0; }
    void enterEventImpl_() override;
    void calcEventImpl_() override;
    void loadEventParamsImpl_() override;
    virtual void calcCurrentLat(f32* lat);
    virtual void calcCurrentLng(f32* lng);
    virtual void onParamsUpdatedMaybe() {}
    virtual bool shouldFinish() { return true; }
    virtual f32 getLatMin();
    virtual f32 getLatMax();
    virtual f32 getLatStickScale();
    virtual f32 getLngStickScale();
    virtual f32 getDistanceMin();
    virtual f32 getDistanceMax();
    virtual f32 getRadiusNear();
    virtual f32 getRadiusFar();
    virtual f32 getFovyNear();
    virtual f32 getFovyFar();
    virtual f32 getCount();
    virtual f32 getConnect();
    virtual bool isNoConnect();

    ksys::act::BaseProcLink _50;
    sead::Vector3f _60 = sead::Vector3f::zero;
    f32 _6c = act::normalizeAngleDeg(0.0f);
    f32 _70 = act::normalizeAngleDeg(0.0f);
    f32 _74 = act::normalizeAngleDeg(0.0f);
    f32 _78 = act::normalizeAngleDeg(0.0f);
    sead::Vector3f _7c = sead::Vector3f::zero;
    sead::Vector3f _88 = sead::Vector3f::zero;
    f32 _94{};
    f32 _98{};
    f32 _9c{};
    f32 _a0{};
    f32 _a4{};
    f32 _a8{};
    f32 mTimer{};
    act::SineEaseTimer _b0;
    // dynamic_param at offset 0xd0
    float* mHeightOffset_d{};
    f32 _d8{};
    f32 _dc{};
    f32 _e0{};
    f32 _e4{};
    f32 _e8{};
    f32 _ec{};
    f32 _f0{};
    bool _f4{};
    bool _f5{};
};

}  // namespace uking::action
