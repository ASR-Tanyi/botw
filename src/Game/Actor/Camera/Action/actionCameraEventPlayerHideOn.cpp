#include "Game/Actor/Camera/Action/actionCameraEventPlayerHideOn.h"
#include "Game/Actor/Camera/actCamera.h"

namespace uking::action {

CameraEventPlayerHideOn::CameraEventPlayerHideOn(const InitArg& arg) : ksys::act::ai::Action(arg) {}

bool CameraEventPlayerHideOn::oneShot_() {
    auto* actor = mActor;
    if (!actor)
        return true;
    if (auto* camera = sead::DynamicCast<act::Camera>(actor))
        camera->getControlBlock().getFlags().reset(act::CameraControlFlags::PlayerHideOff);
    return true;
}

}  // namespace uking::action
