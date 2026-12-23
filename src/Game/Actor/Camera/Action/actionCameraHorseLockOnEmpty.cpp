#include "Game/Actor/Camera/Action/actionCameraHorseLockOnEmpty.h"
#include "Game/Actor/Camera/actCamera.h"

namespace uking::action {

CameraHorseLockOnEmpty::CameraHorseLockOnEmpty(const InitArg& arg) : CameraAction(arg) {}

void CameraHorseLockOnEmpty::enterImpl_() {
    CameraAction::enterImpl_();
}

void CameraHorseLockOnEmpty::loadParamsImpl_() {
    getStaticParam(&mLatSlow_s, "latSlow");
    getStaticParam(&mLatFast_s, "latFast");
    getStaticParam(&mLatControlRangeUp_s, "latControlRangeUp");
    getStaticParam(&mLatControlRangeDown_s, "latControlRangeDown");
    getStaticParam(&mLatCus_s, "latCus");
    getStaticParam(&mLngControlRange_s, "lngControlRange");
    getStaticParam(&mLngCus_s, "lngCus");
    getStaticParam(&mRadiusSlow_s, "radiusSlow");
    getStaticParam(&mRadiusFast_s, "radiusFast");
    getStaticParam(&mRadiusCus_s, "radiusCus");
    getStaticParam(&mWorldBaseOffset_s, "worldBaseOffset");
    getStaticParam(&mPlayerBaseOffset_s, "playerBaseOffset");
    getStaticParam(&mAtHCus_s, "atHCus");
    getStaticParam(&mAtVCus_s, "atVCus");
    getStaticParam(&mFovySlow_s, "fovySlow");
    getStaticParam(&mFovyFast_s, "fovyFast");
    getStaticParam(&mFovyCus_s, "fovyCus");
    getStaticParam(&mStartCus_s, "startCus");
    getStaticParam(&mSpeedMin_s, "speedMin");
    getStaticParam(&mSpeedMax_s, "speedMax");
}

void CameraHorseLockOnEmpty::leaveImpl_() {
    if (auto* camera = getCamera())
        camera->getFlags1058().reset(1);
}

}  // namespace uking::action
