#include "Game/Actor/Camera/Action/actionCameraLockOn.h"

namespace uking::action {

CameraLockOn::CameraLockOn(const InitArg& arg) : CameraTrackBase(arg) {}

f32 CameraLockOn::getFitViewRateH() {
    return CameraTrackBase::getFitViewRateH();
}

}  // namespace uking::action
