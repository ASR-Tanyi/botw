#include "Game/Actor/Camera/AI/aiCameraEvent.h"

namespace uking::ai {

CameraEvent::CameraEvent(const InitArg& arg) : CameraAI(arg) {}

bool CameraEvent::initImpl_(sead::Heap* heap) {
    return initEventImpl_(heap);
}

void CameraEvent::enterImpl_(ksys::act::ai::InlineParamPack* params) {
    enterEventImpl_(params);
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

}  // namespace uking::ai
