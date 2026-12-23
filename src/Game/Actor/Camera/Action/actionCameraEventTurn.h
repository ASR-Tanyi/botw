#pragma once

#include "Game/Actor/Camera/Action/actionCameraEvent.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraEventTurn : public CameraEvent {
    SEAD_RTTI_OVERRIDE(CameraEventTurn, CameraEvent)
public:
    explicit CameraEventTurn(const InitArg& arg);

protected:
    void enterEventImpl_() override;
    void calcEventImpl_() override;
    void loadEventParamsImpl_() override;

    act::CameraState _4c;
    f32 mTimer{};
    act::SineEaseTimer _88;
    // dynamic_param at offset 0xa8
    int* mReviseModeRunning_d{};
    // dynamic_param at offset 0xb0
    float* mPosX_d{};
    // dynamic_param at offset 0xb8
    float* mPosY_d{};
    // dynamic_param at offset 0xc0
    float* mPosZ_d{};
    // dynamic_param at offset 0xc8
    float* mCount_d{};
    // dynamic_param at offset 0xd0
    float* mCushion_d{};
    bool _d8 = true;
};

}  // namespace uking::action
