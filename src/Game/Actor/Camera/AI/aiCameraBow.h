#pragma once

#include "Game/Actor/Camera/AI/aiCameraAI.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class CameraBow : public CameraAI {
    SEAD_RTTI_OVERRIDE(CameraBow, CameraAI)
public:
    explicit CameraBow(const InitArg& arg);

protected:
    bool initImpl_(sead::Heap* heap) override;
};

}  // namespace uking::ai
