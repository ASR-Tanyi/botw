#include "Game/Actor/Camera/Action/actionCameraEvent.h"

namespace uking::action {

CameraEvent::CameraEvent(const InitArg& arg) : CameraAction(arg) {}

bool CameraEvent::initImpl_(sead::Heap* heap) {
    return initEventImpl_(heap);
}

void CameraEvent::calcImpl_() {
    calcEventImpl_();
}

void CameraEvent::leaveImpl_() {
    leaveEventImpl_();
}

void CameraEvent::loadParamsImpl_() {
    loadEventParamsImpl_();
}

}  // namespace uking::action
