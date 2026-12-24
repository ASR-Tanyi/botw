#include "Game/Actor/Camera/Action/actionCameraEventOverwriteFar.h"
#include "Game/Actor/Camera/actCamera.h"

namespace uking::action {

CameraEventOverwriteFar::CameraEventOverwriteFar(const InitArg& arg)
    : ksys::act::ai::Action(arg), act::CameraAccessor(this) {}

void CameraEventOverwriteFar::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* camera = getCamera())
        camera->getControlBlock().setFarClip(*mFar_d);
}

void CameraEventOverwriteFar::leave_() {
    if (auto* camera = getCamera())
        camera->getControlBlock().clearFarClipOverride();
}

void CameraEventOverwriteFar::loadParams_() {
    getDynamicParam_2(&mFar_d, "Far");
}

}  // namespace uking::action
