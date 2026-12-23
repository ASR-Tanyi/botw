#pragma once

#include "Game/Actor/Camera/Action/actionCameraEventAnimBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraEventAnimFlowBase : public CameraEventAnimBase {
    SEAD_RTTI_OVERRIDE(CameraEventAnimFlowBase, CameraEventAnimBase)
public:
    explicit CameraEventAnimFlowBase(const InitArg& arg);

protected:
    void resetElapsedTime() override;
    void updateElapsedTime() override;
    f32 getElapsedTime() override;

    f32 mTimer{};
};

}  // namespace uking::action
