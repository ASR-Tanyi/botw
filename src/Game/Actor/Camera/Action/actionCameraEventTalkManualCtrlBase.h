#pragma once

#include "Game/Actor/Camera/Action/actionCameraEvent.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraEventTalkManualCtrlBase : public CameraEvent {
    SEAD_RTTI_OVERRIDE(CameraEventTalkManualCtrlBase, CameraEvent)
public:
    explicit CameraEventTalkManualCtrlBase(const InitArg& arg);

protected:
};

}  // namespace uking::action
