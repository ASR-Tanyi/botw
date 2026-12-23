#pragma once

#include <container/seadSafeArray.h>
#include <math/seadVector.h>
#include "Game/Actor/Camera/Action/actionCameraEvent.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraEventMultiTalk : public CameraEvent {
    SEAD_RTTI_OVERRIDE(CameraEventMultiTalk, CameraEvent)
public:
    explicit CameraEventMultiTalk(const InitArg& arg);

protected:
    struct TargetParams {
        int* target_actor{};
        sead::SafeString actor_name{};
        sead::SafeString unique_name{};
    };

    void enterEventImpl_() override;
    void calcEventImpl_() override;
    void leaveEventImpl_() override {}
    void loadEventParamsImpl_() override;

    sead::Vector3f _4c = sead::Vector3f::zero;
    f32 _58{};
    f32 _5c{};
    sead::Vector3f _60 = sead::Vector3f::zero;
    sead::Vector3f _6c = sead::Vector3f::zero;
    f32 _78{};
    f32 _7c{};
    f32 _80{};
    f32 _84{};
    f32 _88{};
    act::SineEaseTimer _90;
    sead::SafeArray<act::CameraEventMultiTalkTargetMaybe, 3> mTargets;
    s32 _260{};
    // static_param at offset 0x268
    const float* mLatMin_s{};
    // static_param at offset 0x270
    const float* mLatMax_s{};
    // static_param at offset 0x278
    const float* mLatStickScale_s{};
    // static_param at offset 0x280
    const float* mLngStickScale_s{};
    // static_param at offset 0x288
    const float* mRadiusOffset_s{};
    // static_param at offset 0x290
    const float* mConnect_s{};
    // dynamic_param at offset 0x298
    float* mFovy_d{};
    sead::SafeArray<TargetParams, 3> mTargetParams{};
    f32 _318{};
    f32 _31c{};
    f32 _320{};
    f32 _324{};
    f32 _328{};
    bool _32c{};
};

}  // namespace uking::action
