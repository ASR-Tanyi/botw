#pragma once

#include "Game/Actor/Camera/Action/actionCameraEventLookBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraEventLook : public CameraEventLookBase {
    SEAD_RTTI_OVERRIDE(CameraEventLook, CameraEventLookBase)
public:
    explicit CameraEventLook(const InitArg& arg);

protected:
};

}  // namespace uking::action
