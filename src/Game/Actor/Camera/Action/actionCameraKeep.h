#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Camera/Action/actionCameraAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class CameraKeep : public CameraAction {
    SEAD_RTTI_OVERRIDE(CameraKeep, CameraAction)
public:
    explicit CameraKeep(const InitArg& arg);

protected:
    bool isFinished() const override;
    void enterImpl_() override;
    void calcImpl_() override;
    void updateFramesSinceEvent() override;
    bool isInterrupted() const;

    sead::Vector3f _4c = sead::Vector3f::zero;
    s32 _58 = 1007871;
};

}  // namespace uking::action
