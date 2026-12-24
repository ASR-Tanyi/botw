#include "Game/Actor/Camera/Action/actionCameraEventOverwriteNear.h"
#include "Game/Actor/Camera/actCamera.h"

namespace uking::action {

CameraEventOverwriteNear::CameraEventOverwriteNear(const InitArg& arg)
    : ksys::act::ai::Action(arg), act::CameraAccessor(this) {}

void CameraEventOverwriteNear::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* camera = getCamera())
        camera->getControlBlock().setNearClip(*mNear_d);
}

void CameraEventOverwriteNear::leave_() {
    if (auto* camera = getCamera())
        camera->getControlBlock().clearNearClipOverride();
}

void CameraEventOverwriteNear::loadParams_() {
    getDynamicParam_2(&mNear_d, "Near");
}

}  // namespace uking::action
