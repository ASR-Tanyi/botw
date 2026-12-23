#include "Game/Actor/Camera/Action/actionCameraEventLook.h"

namespace uking::action {

CameraEventLook::CameraEventLook(const InitArg& arg) : CameraEventLookBase(arg) {}

void CameraEventLook::loadEventParamsImpl_() {
    CameraEventLookBase::loadEventParamsImpl_();
    getDynamicParam(&mTargetUniqueName_d, "TargetUniqueName");
}

}  // namespace uking::action
