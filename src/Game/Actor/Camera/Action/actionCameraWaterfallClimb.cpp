#include "Game/Actor/Camera/Action/actionCameraWaterfallClimb.h"

namespace uking::action {

CameraWaterfallClimb::CameraWaterfallClimb(const InitArg& arg) : CameraAction(arg) {}

void CameraWaterfallClimb::enterImpl_() {
    CameraAction::enterImpl_();
}

void CameraWaterfallClimb::loadParamsImpl_() {
    getStaticParam(&mLat_s, "Lat");
    getStaticParam(&mLng_s, "Lng");
    getStaticParam(&mRadius_s, "Radius");
    getStaticParam(&mHeightAllowance_s, "HeightAllowance");
    getStaticParam(&mManualHeightMin_s, "ManualHeightMin");
    getStaticParam(&mManualHeightMax_s, "ManualHeightMax");
    getStaticParam(&mOffsetY_s, "OffsetY");
    getStaticParam(&mFovy_s, "Fovy");
}

}  // namespace uking::action
