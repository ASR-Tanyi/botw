#include "Game/Actor/Camera/Action/actionCameraEventPlayerHideOff.h"

namespace uking::action {

CameraEventPlayerHideOff::CameraEventPlayerHideOff(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

bool CameraEventPlayerHideOff::oneShot_() {
    return ksys::act::ai::Action::oneShot_();
}

}  // namespace uking::action
