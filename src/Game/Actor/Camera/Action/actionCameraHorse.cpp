#include "Game/Actor/Camera/Action/actionCameraHorse.h"

namespace uking::action {

CameraHorse::CameraHorse(const InitArg& arg) : CameraAction(arg) {}

void CameraHorse::enterImpl_() {
    CameraAction::enterImpl_();
}

void CameraHorse::loadParamsImpl_() {
    getStaticParam(&mLatSlow_s, "latSlow");
    getStaticParam(&mLatFast_s, "latFast");
    getStaticParam(&mLatCus_s, "latCus");
    getStaticParam(&mLatMin_s, "latMin");
    getStaticParam(&mLatMax_s, "latMax");
    getStaticParam(&mLngCusSlow_s, "lngCusSlow");
    getStaticParam(&mLngCusFast_s, "lngCusFast");
    getStaticParam(&mLngCusParallel_s, "LngCusParallel");
    getStaticParam(&mLngCusVertical_s, "LngCusVertical");
    getStaticParam(&mRadiusSlow_s, "radiusSlow");
    getStaticParam(&mRadiusFast_s, "radiusFast");
    getStaticParam(&mRadiusCus_s, "radiusCus");
    getStaticParam(&mSideOffsetSlow_s, "sideOffsetSlow");
    getStaticParam(&mSideOffsetFast_s, "sideOffsetFast");
    getStaticParam(&mSideOffsetCus_s, "sideOffsetCus");
    getStaticParam(&mOffsetYMin_s, "OffsetYMin");
    getStaticParam(&mOffsetYMax_s, "OffsetYMax");
    getStaticParam(&mAtHCusSlow_s, "AtHCusSlow");
    getStaticParam(&mAtHCusFast_s, "AtHCusFast");
    getStaticParam(&mAtVCusSlow_s, "AtVCusSlow");
    getStaticParam(&mAtVCusFast_s, "AtVCusFast");
    getStaticParam(&mFovySlow_s, "fovySlow");
    getStaticParam(&mFovyFast_s, "fovyFast");
    getStaticParam(&mFovyCus_s, "fovyCus");
    getStaticParam(&mStartCus_s, "startCus");
    getStaticParam(&mSpeedMin_s, "speedMin");
    getStaticParam(&mSpeedMax_s, "speedMax");
    getStaticParam(&mHandlingRateCoefficient_s, "HandlingRateCoefficient");
    getStaticParam(&mHandlingRateReturnSpeed_s, "HandlingRateReturnSpeed");
    getStaticParam(&mSideOffsetCusNoInput_s, "sideOffsetCusNoInput");
}

}  // namespace uking::action
