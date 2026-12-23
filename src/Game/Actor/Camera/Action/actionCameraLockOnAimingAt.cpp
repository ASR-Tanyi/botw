#include "Game/Actor/Camera/Action/actionCameraLockOnAimingAt.h"

namespace uking::action {

CameraLockOnAimingAt::CameraLockOnAimingAt(const InitArg& arg) : CameraAction(arg) {}

void CameraLockOnAimingAt::enterImpl_() {
    CameraAction::enterImpl_();
}

void CameraLockOnAimingAt::loadParamsImpl_() {
    getStaticParam(&mLatMin_s, "LatMin");
    getStaticParam(&mLatMax_s, "LatMax");
    getStaticParam(&mInputRangeNearDist_s, "InputRangeNearDist");
    getStaticParam(&mLatInputRange_s, "LatInputRange");
    getStaticParam(&mLngInputRange_s, "LngInputRange");
    getStaticParam(&mInputRangeFarDist_s, "InputRangeFarDist");
    getStaticParam(&mLatInputRangeFar_s, "LatInputRangeFar");
    getStaticParam(&mLngInputRangeFar_s, "LngInputRangeFar");
    getStaticParam(&mRadius_s, "Radius");
    getStaticParam(&mOffsetX_s, "OffsetX");
    getStaticParam(&mOffsetY_s, "OffsetY");
    getStaticParam(&mFovy_s, "Fovy");
    getStaticParam(&mGyro_s, "Gyro");
}

}  // namespace uking::action
