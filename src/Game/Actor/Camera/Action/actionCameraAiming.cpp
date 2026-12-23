#include "Game/Actor/Camera/Action/actionCameraAiming.h"
#include "Game/Actor/Camera/actCamera.h"

namespace uking::action {

CameraAiming::CameraAiming(const InitArg& arg) : CameraAction(arg) {}

void CameraAiming::enterImpl_() {
    CameraAction::enterImpl_();
}

void CameraAiming::loadParamsImpl_() {
    getStaticParam(&mLatMin_s, "latMin");
    getStaticParam(&mLatMax_s, "latMax");
    getStaticParam(&mLatOffset_s, "LatOffset");
    getStaticParam(&mLatStickScale_s, "latStickScale");
    getStaticParam(&mLngStickScale_s, "lngStickScale");
    getStaticParam(&mLatGyroScale_s, "latGyroScale");
    getStaticParam(&mLngGyroScale_s, "lngGyroScale");
    getStaticParam(&mRadiusMin_s, "radiusMin");
    getStaticParam(&mRadiusMax_s, "radiusMax");
    getStaticParam(&mRadiusMinLat_s, "radiusMinLat");
    getStaticParam(&mRadiusMaxLat_s, "radiusMaxLat");
    getStaticParam(&mRadiusCus_s, "radiusCus");
    getStaticParam(&mSideOffset_s, "sideOffset");
    getStaticParam(&mWorldBaseOffset_s, "worldBaseOffset");
    getStaticParam(&mOffsetZ_s, "OffsetZ");
    getStaticParam(&mOffsetZMin_s, "OffsetZMin");
    getStaticParam(&mOffsetZMax_s, "OffsetZMax");
    getStaticParam(&mAtCus_s, "atCus");
    getStaticParam(&mFovy_s, "fovy");
    getStaticParam(&mGyro_s, "gyro");
    getStaticParam(&mConnectType_s, "ConnectType");
    getStaticParam(&mConnect_s, "Connect");
}

void CameraAiming::leaveImpl_() {
    if (auto* camera = getCamera())
        camera->getFlags1058().reset(1);
}

}  // namespace uking::action
