#include "Game/Actor/Camera/Action/actionCameraEventPolarCoordPlayer.h"

namespace uking::action {

CameraEventPolarCoordPlayer::CameraEventPolarCoordPlayer(const InitArg& arg)
    : CameraEventPolarCoord(arg) {}

void CameraEventPolarCoordPlayer::initParams() {
    CameraEventPolarCoord::initParams();
}

}  // namespace uking::action
