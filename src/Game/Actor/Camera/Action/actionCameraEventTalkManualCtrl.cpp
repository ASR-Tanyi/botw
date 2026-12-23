#include "Game/Actor/Camera/Action/actionCameraEventTalkManualCtrl.h"

namespace uking::action {

CameraEventTalkManualCtrl::CameraEventTalkManualCtrl(const InitArg& arg)
    : CameraEventTalkManualCtrlBase(arg) {}

void CameraEventTalkManualCtrl::loadEventParamsImpl_() {
    CameraEventTalkManualCtrlBase::loadEventParamsImpl_();
    getStaticParam(&mLatMin_s, "LatMin");
    getStaticParam(&mLatMax_s, "LatMax");
    getStaticParam(&mLatStickScale_s, "LatStickScale");
    getStaticParam(&mLngStickScale_s, "LngStickScale");
    getStaticParam(&mDistanceMin_s, "DistanceMin");
    getStaticParam(&mDistanceMax_s, "DistanceMax");
    getStaticParam(&mRadiusNear_s, "RadiusNear");
    getStaticParam(&mRadiusFar_s, "RadiusFar");
    getStaticParam(&mFovyNear_s, "FovyNear");
    getStaticParam(&mFovyFar_s, "FovyFar");
    getStaticParam(&mConnect_s, "Connect");
    getDynamicParam_2(&mNoConnect_d, "NoConnect");
}

f32 CameraEventTalkManualCtrl::getLatMin() {
    return *mLatMin_s;
}

f32 CameraEventTalkManualCtrl::getLatMax() {
    return *mLatMax_s;
}

f32 CameraEventTalkManualCtrl::getLatStickScale() {
    return *mLatStickScale_s;
}

f32 CameraEventTalkManualCtrl::getLngStickScale() {
    return *mLngStickScale_s;
}

f32 CameraEventTalkManualCtrl::getDistanceMin() {
    return *mDistanceMin_s;
}

f32 CameraEventTalkManualCtrl::getDistanceMax() {
    return *mDistanceMax_s;
}

f32 CameraEventTalkManualCtrl::getRadiusNear() {
    return *mRadiusNear_s;
}

f32 CameraEventTalkManualCtrl::getRadiusFar() {
    return *mRadiusFar_s;
}

f32 CameraEventTalkManualCtrl::getFovyNear() {
    return *mFovyNear_s;
}

f32 CameraEventTalkManualCtrl::getFovyFar() {
    return *mFovyFar_s;
}

f32 CameraEventTalkManualCtrl::getConnect() {
    return *mConnect_s;
}

bool CameraEventTalkManualCtrl::isNoConnect() {
    return *mNoConnect_d;
}

}  // namespace uking::action
