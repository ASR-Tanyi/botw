#pragma once

#include "Game/Actor/Camera/Action/actionCameraEvent.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraEventGameOver : public CameraEvent {
    SEAD_RTTI_OVERRIDE(CameraEventGameOver, CameraEvent)
public:
    explicit CameraEventGameOver(const InitArg& arg);

protected:
    void enterEventImpl_() override;
    void calcEventImpl_() override;
    void loadEventParamsImpl_() override;

    f32 _4c{};
    f32 _50{};
    f32 _54{};
    f32 _58{};
    act::SineEaseTimer _60;
    s32 _80 = 1;
    // static_param at offset 0x88
    const float* mLat_s{};
    // static_param at offset 0x90
    const float* mRadius_s{};
    // static_param at offset 0x98
    const float* mOffsetY_s{};
    // static_param at offset 0xa0
    const float* mFovy_s{};
    // static_param at offset 0xa8
    const float* mCount_s{};
};

}  // namespace uking::action
