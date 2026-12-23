#pragma once

#include "Game/Actor/Camera/Action/actionCameraEventLookBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraEventLookDirect : public CameraEventLookBase {
    SEAD_RTTI_OVERRIDE(CameraEventLookDirect, CameraEventLookBase)
public:
    explicit CameraEventLookDirect(const InitArg& arg);

protected:
    void* _120{};
    void* _128{};
    void* _130{};
    void* _138{};
    void* _140{};
    void* _148{};
};

}  // namespace uking::action
