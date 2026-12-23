#include "Game/Actor/Camera/Action/actionCameraWaterRemainsHowling.h"

namespace uking::action {

CameraWaterRemainsHowling::CameraWaterRemainsHowling(const InitArg& arg) : CameraAction(arg) {}

void CameraWaterRemainsHowling::enterImpl_() {
    CameraAction::enterImpl_();
}

void CameraWaterRemainsHowling::loadParamsImpl_() {
    getStaticParam(&mRadius_s, "Radius");
    getStaticParam(&mRadiusFromPlayer_s, "RadiusFromPlayer");
    getStaticParam(&mAtY_s, "AtY");
    getStaticParam(&mAtOffsetZ_s, "AtOffsetZ");
    getStaticParam(&mWaterAvoid4At_s, "WaterAvoid4At");
    getStaticParam(&mWaterAvoid4CameraPos_s, "WaterAvoid4CameraPos");
    getStaticParam(&mFovy_s, "Fovy");
    getStaticParam(&mConnect_s, "Connect");
}

}  // namespace uking::action
