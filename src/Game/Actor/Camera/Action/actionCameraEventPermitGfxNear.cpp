#include "Game/Actor/Camera/Action/actionCameraEventPermitGfxNear.h"

namespace uking::action {

CameraEventPermitGfxNear::CameraEventPermitGfxNear(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

bool CameraEventPermitGfxNear::oneShot_() {
    return ksys::act::ai::Action::oneShot_();
}

}  // namespace uking::action
