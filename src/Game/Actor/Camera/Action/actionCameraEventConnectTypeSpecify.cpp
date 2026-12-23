#include "Game/Actor/Camera/Action/actionCameraEventConnectTypeSpecify.h"

namespace uking::action {

CameraEventConnectTypeSpecify::CameraEventConnectTypeSpecify(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

bool CameraEventConnectTypeSpecify::oneShot_() {
    return ksys::act::ai::Action::oneShot_();
}

}  // namespace uking::action
