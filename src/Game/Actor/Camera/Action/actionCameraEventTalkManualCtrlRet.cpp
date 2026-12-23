#include "Game/Actor/Camera/Action/actionCameraEventTalkManualCtrlRet.h"

namespace uking::action {

CameraEventTalkManualCtrlRet::CameraEventTalkManualCtrlRet(const InitArg& arg)
    : CameraEventTalkManualCtrlBase(arg) {}

void CameraEventTalkManualCtrlRet::loadEventParamsImpl_() {
    CameraEventTalkManualCtrlBase::loadEventParamsImpl_();
    getStaticParam(&mSavePoint_s, "SavePoint");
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
    getDynamicParam_2(&mCount_d, "Count");
    getDynamicParam_2(&mReturn_d, "Return");
    getDynamicParam_2(&mNoConnect_d, "NoConnect");
}

f32 CameraEventTalkManualCtrlRet::getLatMin() {
    return *mLatMin_s;
}

f32 CameraEventTalkManualCtrlRet::getLatMax() {
    return *mLatMax_s;
}

f32 CameraEventTalkManualCtrlRet::getLatStickScale() {
    return *mLatStickScale_s;
}

f32 CameraEventTalkManualCtrlRet::getLngStickScale() {
    return *mLngStickScale_s;
}

f32 CameraEventTalkManualCtrlRet::getDistanceMin() {
    return *mDistanceMin_s;
}

f32 CameraEventTalkManualCtrlRet::getDistanceMax() {
    return *mDistanceMax_s;
}

f32 CameraEventTalkManualCtrlRet::getRadiusNear() {
    return *mRadiusNear_s;
}

f32 CameraEventTalkManualCtrlRet::getRadiusFar() {
    return *mRadiusFar_s;
}

f32 CameraEventTalkManualCtrlRet::getFovyNear() {
    return *mFovyNear_s;
}

f32 CameraEventTalkManualCtrlRet::getFovyFar() {
    return *mFovyFar_s;
}

f32 CameraEventTalkManualCtrlRet::getCount() {
    return *mCount_d;
}

f32 CameraEventTalkManualCtrlRet::getConnect() {
    return *mConnect_s;
}

bool CameraEventTalkManualCtrlRet::isNoConnect() {
    return *mNoConnect_d;
}

}  // namespace uking::action
