#pragma once

#include "Game/Actor/Camera/Action/actionCameraAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraWaterfallClimb : public CameraAction {
    SEAD_RTTI_OVERRIDE(CameraWaterfallClimb, CameraAction)
public:
    explicit CameraWaterfallClimb(const InitArg& arg);

protected:
};

}  // namespace uking::action
