#include "Game/Actor/Camera/Action/actionCameraLockOn.h"

namespace uking::action {

CameraLockOn::CameraLockOn(const InitArg& arg) : CameraTrackBase(arg) {}

f32 CameraLockOn::getFitViewRateH() {
    return act::getCameraLockOnFitViewRateH();
}

f32 CameraLockOn::getFitViewRateV() {
    return act::getCameraLockOnFitViewRateV();
}

}  // namespace uking::action
