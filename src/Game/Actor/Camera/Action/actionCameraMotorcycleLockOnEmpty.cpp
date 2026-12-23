#include "Game/Actor/Camera/Action/actionCameraMotorcycleLockOnEmpty.h"
#include "Game/Actor/Camera/actCamera.h"

namespace uking::action {

CameraMotorcycleLockOnEmpty::CameraMotorcycleLockOnEmpty(const InitArg& arg) : CameraAction(arg) {}

void CameraMotorcycleLockOnEmpty::enterImpl_() {
    CameraAction::enterImpl_();
}

void CameraMotorcycleLockOnEmpty::loadParamsImpl_() {
    getStaticParam(&mSpeedMax_s, "SpeedMax");
    getStaticParam(&mSpeedMin_s, "SpeedMin");
    getStaticParam(&mLatitudeMin_s, "LatitudeMin");
    getStaticParam(&mLatitudeMax_s, "LatitudeMax");
    getStaticParam(&mAutoLatitudeSlow_s, "AutoLatitudeSlow");
    getStaticParam(&mAutoLatitudeFast_s, "AutoLatitudeFast");
    getStaticParam(&mAutoLatitudeB2ICushion_s, "AutoLatitudeB2ICushion");
    getStaticParam(&mAutoLngBaseCushion_s, "AutoLngBaseCushion");
    getStaticParam(&mAutoLngMaxRotSpeed_s, "AutoLngMaxRotSpeed");
    getStaticParam(&mCameraRadiusSlow_s, "CameraRadiusSlow");
    getStaticParam(&mCameraRadiusFast_s, "CameraRadiusFast");
    getStaticParam(&mCameraRadiusB2ICushion_s, "CameraRadiusB2ICushion");
    getStaticParam(&mCameraFollowRotCushion_s, "CameraFollowRotCushion");
    getStaticParam(&mCameraFollowPosCushionX_s, "CameraFollowPosCushionX");
    getStaticParam(&mCameraFollowPosCushionYUp_s, "CameraFollowPosCushionYUp");
    getStaticParam(&mCameraFollowPosCushionYDown_s, "CameraFollowPosCushionYDown");
    getStaticParam(&mCameraFollowPosCushionZ_s, "CameraFollowPosCushionZ");
    getStaticParam(&mFovySlow_s, "FovySlow");
    getStaticParam(&mFovyFast_s, "FovyFast");
    getStaticParam(&mFovyBaseCushion_s, "FovyBaseCushion");
    getStaticParam(&mSwitchingCushionRate_s, "SwitchingCushionRate");
    getStaticParam(&mAtOffsetWorld_s, "AtOffsetWorld");
    getStaticParam(&mAtOffsetLocal_s, "AtOffsetLocal");
}

void CameraMotorcycleLockOnEmpty::leaveImpl_() {
    if (auto* camera = getCamera())
        camera->getFlags1058().reset(1);
}

}  // namespace uking::action
