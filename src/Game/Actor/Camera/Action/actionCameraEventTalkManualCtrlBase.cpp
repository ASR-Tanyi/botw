#include "Game/Actor/Camera/Action/actionCameraEventTalkManualCtrlBase.h"

namespace uking::action {

CameraEventTalkManualCtrlBase::CameraEventTalkManualCtrlBase(const InitArg& arg)
    : CameraEvent(arg) {}

s64 CameraEventTalkManualCtrlBase::isTalkCamera() {
    return 1;
}

void CameraEventTalkManualCtrlBase::loadEventParamsImpl_() {
    getDynamicParam(&mHeightOffset_d, "HeightOffset");
}

f32 CameraEventTalkManualCtrlBase::getLatMin() {
    return -50.0f;
}

f32 CameraEventTalkManualCtrlBase::getLatMax() {
    return 50.0f;
}

f32 CameraEventTalkManualCtrlBase::getLatStickScale() {
    return 1.0f;
}

f32 CameraEventTalkManualCtrlBase::getLngStickScale() {
    return 1.0f;
}

f32 CameraEventTalkManualCtrlBase::getDistanceMin() {
    return 1.0f;
}

f32 CameraEventTalkManualCtrlBase::getDistanceMax() {
    return 10.0f;
}

f32 CameraEventTalkManualCtrlBase::getRadiusNear() {
    return 8.0f;
}

f32 CameraEventTalkManualCtrlBase::getRadiusFar() {
    return 20.0f;
}

f32 CameraEventTalkManualCtrlBase::getFovyNear() {
    return 0.87f;
}

f32 CameraEventTalkManualCtrlBase::getFovyFar() {
    return 0.88f;
}

f32 CameraEventTalkManualCtrlBase::getCount() {
    return -1.0f;
}

f32 CameraEventTalkManualCtrlBase::getConnect() {
    return 1.0f;
}

bool CameraEventTalkManualCtrlBase::isNoConnect() {
    return false;
}

}  // namespace uking::action
