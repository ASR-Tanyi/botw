#include "Game/Actor/Camera/Action/actionCameraEventConnectTypeSpecify.h"
#include "Game/Actor/Camera/actCamera.h"

namespace uking::action {

CameraEventConnectTypeSpecify::CameraEventConnectTypeSpecify(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

bool CameraEventConnectTypeSpecify::oneShot_() {
    auto* actor = mActor;
    if (!actor)
        return true;
    if (auto* camera = sead::DynamicCast<act::Camera>(actor))
        camera->getControlBlock().getFlags().set(act::CameraControlFlags::ConnectTypeSpecified);
    return true;
}

}  // namespace uking::action
