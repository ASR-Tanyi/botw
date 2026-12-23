#include "Game/Actor/Camera/Action/actionCameraKeep.h"
#include "Game/Actor/Camera/actCamera.h"

namespace uking::action {

CameraKeep::CameraKeep(const InitArg& arg) : CameraAction(arg) {}

bool CameraKeep::isFinished() const {
    if (isInterrupted())
        return true;
    return CameraAction::isFinished();
}

void CameraKeep::enterImpl_() {
    if (auto* camera = getCamera())
        camera->getMtxAd0().getTranslation(_4c);
}

void CameraKeep::calcImpl_() {
    if (isFinished() || isFailed())
        return;
    if (isInterrupted())
        setFinished();
}

void CameraKeep::updateFramesSinceEvent() {
    if (auto* camera = getCamera())
        camera->getFramesSinceEvent() = 0;
}

}  // namespace uking::action
