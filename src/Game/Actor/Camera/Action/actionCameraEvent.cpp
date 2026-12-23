#include "Game/Actor/Camera/Action/actionCameraEvent.h"
#include "Game/Actor/Camera/actCamera.h"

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

void CameraEvent::enterImpl_() {
    if (auto* camera = getCamera())
        camera->commitStateOffsets();
    enterEventImpl_();
}

void CameraEvent::updateFramesSinceEvent() {
    if (auto* camera = getCamera())
        camera->getFramesSinceEvent() = 0;
}

}  // namespace uking::action
