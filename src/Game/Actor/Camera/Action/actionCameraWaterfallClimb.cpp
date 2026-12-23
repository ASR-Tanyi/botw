#include "Game/Actor/Camera/Action/actionCameraWaterfallClimb.h"
#include "Game/Actor/Camera/actCamera.h"

namespace uking::action {

CameraWaterfallClimb::CameraWaterfallClimb(const InitArg& arg) : CameraAction(arg) {}

void CameraWaterfallClimb::enterImpl_() {
    _4c = 3;
    _10c = false;
    _94 = 0;
    if (auto* camera = getCamera())
        camera->getFlags1058().reset(1);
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
