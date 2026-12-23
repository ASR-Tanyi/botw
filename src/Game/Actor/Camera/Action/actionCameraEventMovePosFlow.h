#pragma once

#include "Game/Actor/Camera/Action/actionCameraEventMovePosBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraEventMovePosFlow : public CameraEventMovePosBase {
    SEAD_RTTI_OVERRIDE(CameraEventMovePosFlow, CameraEventMovePosBase)
public:
    explicit CameraEventMovePosFlow(const InitArg& arg);

protected:
    void loadEventParamsImpl_() override;
    f32 getPatternFovy(const MovePattern& pattern) override;
    bool isAccept1FrameDelay() override;

    // dynamic_param at offset 0x360
    bool* mAccept1FrameDelay_d{};
};

}  // namespace uking::action
