#pragma once

#include "Game/Actor/Camera/AI/aiCameraAI.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class CameraTool : public CameraAI {
    SEAD_RTTI_OVERRIDE(CameraTool, CameraAI)
public:
    explicit CameraTool(const InitArg& arg);

protected:
    bool initImpl_(sead::Heap* heap) override;
};

}  // namespace uking::ai
