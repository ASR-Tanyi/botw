#include "Game/Actor/Camera/Action/actionCameraEventPlayerHideOn.h"

namespace uking::action {

CameraEventPlayerHideOn::CameraEventPlayerHideOn(const InitArg& arg) : ksys::act::ai::Action(arg) {}

bool CameraEventPlayerHideOn::oneShot_() {
    return ksys::act::ai::Action::oneShot_();
}

}  // namespace uking::action
