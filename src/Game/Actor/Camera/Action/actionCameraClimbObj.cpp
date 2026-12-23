#include "Game/Actor/Camera/Action/actionCameraClimbObj.h"

namespace uking::action {

CameraClimbObj::CameraClimbObj(const InitArg& arg) : CameraAction(arg) {}

bool CameraClimbObj::initImpl_(sead::Heap* heap) {
    return true;
}

void CameraClimbObj::loadParamsImpl_() {
    getStaticParam(&mLat_s, "Lat");
    getStaticParam(&mLatMin_s, "LatMin");
    getStaticParam(&mLatMax_s, "LatMax");
    getStaticParam(&mLatStickScale_s, "LatStickScale");
    getStaticParam(&mLngStickScale_s, "LngStickScale");
    getStaticParam(&mRadius_s, "Radius");
    getStaticParam(&mOffsetY_s, "OffsetY");
    getStaticParam(&mFovy_s, "Fovy");
}

}  // namespace uking::action
