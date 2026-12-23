#include "Game/Actor/Camera/Action/actionCameraKeep.h"

namespace uking::action {

CameraKeep::CameraKeep(const InitArg& arg) : CameraAction(arg) {}

bool CameraKeep::isFinished() const {
    return CameraAction::isFinished();
}

}  // namespace uking::action
