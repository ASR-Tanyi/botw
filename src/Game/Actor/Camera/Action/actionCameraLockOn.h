#pragma once

#include "Game/Actor/Camera/Action/actionCameraTrackBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraLockOn : public CameraTrackBase {
    SEAD_RTTI_OVERRIDE(CameraLockOn, CameraTrackBase)
public:
    explicit CameraLockOn(const InitArg& arg);

protected:
    f32 getFitViewRateH() override;
    f32 getFitViewRateV() override;
    bool updateTargetPositions() override;
    void updateInputState() override;
    void updateMoveSound() override;
    bool isLockOnActive() override;

    bool _1bf{};
};

}  // namespace uking::action
