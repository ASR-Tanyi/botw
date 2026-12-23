#include "Game/Actor/Camera/Action/actionCameraEventMovePosBase.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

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

void CameraEventMovePosBase::acquireTargetActor1Link(
    const ksys::act::ActorLinkConstDataAccess* accessor) {
    if (!accessor)
        return;
    accessor->linkAcquire(&_168);
    if (_168.hasProc()) {
        _357 = 0;
        _356.set(1);
    }
}

void CameraEventMovePosBase::acquireTargetActor2Link(
    const ksys::act::ActorLinkConstDataAccess* accessor) {
    if (!accessor)
        return;
    accessor->linkAcquire(&_178);
    if (_178.hasProc()) {
        _358 = 0;
        _356.set(4);
    }
}

}  // namespace uking::action
