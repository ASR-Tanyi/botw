#pragma once

#include "Game/Actor/Camera/Action/actionCameraEventPolarCoordPlayer.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraEventPolarCoordPlayerRel : public CameraEventPolarCoordPlayer {
    SEAD_RTTI_OVERRIDE(CameraEventPolarCoordPlayerRel, CameraEventPolarCoordPlayer)
public:
    explicit CameraEventPolarCoordPlayerRel(const InitArg& arg);

protected:
};

}  // namespace uking::action
