#include "Game/Actor/Camera/Action/actionCameraEventTalk.h"

namespace uking::action {

CameraEventTalk::CameraEventTalk(const InitArg& arg) : CameraEvent(arg) {}

s64 CameraEventTalk::isTalkCamera() {
    return 1;
}

void CameraEventTalk::loadEventParamsImpl_() {
    getStaticParam(&mDistanceMin_s, "DistanceMin");
    getStaticParam(&mDistanceMax_s, "DistanceMax");
    getStaticParam(&mRadiusNear_s, "RadiusNear");
    getStaticParam(&mRadiusFar_s, "RadiusFar");
    getStaticParam(&mLngNear_s, "LngNear");
    getStaticParam(&mLngFar_s, "LngFar");
    getStaticParam(&mLngRandom_s, "LngRandom");
    getStaticParam(&mLatNear_s, "LatNear");
    getStaticParam(&mLatFar_s, "LatFar");
    getStaticParam(&mFovyNear_s, "FovyNear");
    getStaticParam(&mFovyFar_s, "FovyFar");
    getStaticParam(&mElevationAngleEffect_s, "ElevationAngleEffect");
    getDynamicParam_2(&mHeightOffset_d, "HeightOffset");
    getStaticParam(&mHideCheck_s, "HideCheck");
    getStaticParam(&mLeftOnly_s, "LeftOnly");
    getStaticParam(&mRightOnly_s, "RightOnly");
    getDynamicParam_2(&mNoConnect_d, "NoConnect");
}

}  // namespace uking::action
