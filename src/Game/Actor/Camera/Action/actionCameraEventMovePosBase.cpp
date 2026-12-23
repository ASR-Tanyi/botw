#include "Game/Actor/Camera/Action/actionCameraEventMovePosBase.h"

namespace uking::action {

CameraEventMovePosBase::CameraEventMovePosBase(const InitArg& arg) : CameraEvent(arg) {}

bool CameraEventMovePosBase::handleMessage_(const ksys::Message& message) {
    return CameraEvent::handleMessage_(message);
}

void CameraEventMovePosBase::loadEventParamsImpl_() {
    getDynamicParam_2(&mReviseModeEnd_d, "ReviseModeEnd");
    getDynamicParam_2(&mLatShiftRange_d, "LatShiftRange");
    getDynamicParam_2(&mLngShiftRange_d, "LngShiftRange");
    getDynamicParam_2(&mActorIgnoringCollision_d, "ActorIgnoringCollision");
}

}  // namespace uking::action
