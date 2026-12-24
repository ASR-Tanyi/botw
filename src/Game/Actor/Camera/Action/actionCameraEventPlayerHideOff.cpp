#include "Game/Actor/Camera/Action/actionCameraEventPlayerHideOff.h"
#include "Game/Actor/Camera/actCamera.h"

namespace uking::action {

CameraEventPlayerHideOff::CameraEventPlayerHideOff(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

bool CameraEventPlayerHideOff::oneShot_() {
    auto* actor = mActor;
    if (!actor)
        return true;
    if (auto* camera = sead::DynamicCast<act::Camera>(actor))
        camera->getControlBlock().getFlags().set(act::CameraControlFlags::PlayerHideOff);
    return true;
}

}  // namespace uking::action
