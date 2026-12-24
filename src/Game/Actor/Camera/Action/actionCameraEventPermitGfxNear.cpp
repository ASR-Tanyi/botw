#include "Game/Actor/Camera/Action/actionCameraEventPermitGfxNear.h"
#include "Game/Actor/Camera/actCamera.h"

namespace uking::action {

CameraEventPermitGfxNear::CameraEventPermitGfxNear(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

bool CameraEventPermitGfxNear::oneShot_() {
    auto* actor = mActor;
    if (!actor)
        return true;
    if (auto* camera = sead::DynamicCast<act::Camera>(actor))
        camera->getControlBlock().getFlags().set(act::CameraControlFlags::PermitGfxNear);
    return true;
}

}  // namespace uking::action
