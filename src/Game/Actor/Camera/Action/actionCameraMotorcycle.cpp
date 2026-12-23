#include "Game/Actor/Camera/Action/actionCameraMotorcycle.h"

namespace uking::action {

CameraMotorcycle::CameraMotorcycle(const InitArg& arg) : CameraAction(arg) {}

void CameraMotorcycle::enterImpl_() {
    CameraAction::enterImpl_();
}

void CameraMotorcycle::loadParamsImpl_() {
    getStaticParam(&mSpeedMin_s, "SpeedMin");
    getStaticParam(&mSpeedMax_s, "SpeedMax");
    getStaticParam(&mLatitudeMin_s, "LatitudeMin");
    getStaticParam(&mLatitudeMax_s, "LatitudeMax");
    getStaticParam(&mAutoLatitudeSlow_s, "AutoLatitudeSlow");
    getStaticParam(&mAutoLatitudeFast_s, "AutoLatitudeFast");
    getStaticParam(&mAutoLatitudeB2ICushion_s, "AutoLatitudeB2ICushion");
    getStaticParam(&mCameraRadiusSlow_s, "CameraRadiusSlow");
    getStaticParam(&mCameraRadiusFast_s, "CameraRadiusFast");
    getStaticParam(&mCameraRadiusB2ICushion_s, "CameraRadiusB2ICushion");
    getStaticParam(&mSideOffsetSlow_s, "SideOffsetSlow");
    getStaticParam(&mSideOffsetFast_s, "SideOffsetFast");
    getStaticParam(&mMaxSideOffset_s, "MaxSideOffset");
    getStaticParam(&mSideOffsetCushion_s, "SideOffsetCushion");
    getStaticParam(&mVerticalOffsetSlow_s, "VerticalOffsetSlow");
    getStaticParam(&mVerticalOffsetFast_s, "VerticalOffsetFast");
    getStaticParam(&mVerticalOffetCushion_s, "VerticalOffetCushion");
    getStaticParam(&mAtBaseHCushion_s, "AtBaseHCushion");
    getStaticParam(&mAtBaseVCushion_s, "AtBaseVCushion");
    getStaticParam(&mFollowingRotateCushion_s, "FollowingRotateCushion");
    getStaticParam(&mFollowingTransCushion_s, "FollowingTransCushion");
    getStaticParam(&mFollowingAnglarVelCushion_s, "FollowingAnglarVelCushion");
    getStaticParam(&mAutoLngBaseCushion_s, "AutoLngBaseCushion");
    getStaticParam(&mAutoLngMaxRotSpeed_s, "AutoLngMaxRotSpeed");
    getStaticParam(&mAutoLngMaxRotSpeedSpin_s, "AutoLngMaxRotSpeedSpin");
    getStaticParam(&mSwitchingCushionRate_s, "SwitchingCushionRate");
    getStaticParam(&mAngularVelocityThreshold_s, "AngularVelocityThreshold");
    getStaticParam(&mCameraFollowRotCushion_s, "CameraFollowRotCushion");
    getStaticParam(&mCameraFollowPosCushionX_s, "CameraFollowPosCushionX");
    getStaticParam(&mCameraFollowPosCushionZNormal_s, "CameraFollowPosCushionZNormal");
    getStaticParam(&mCameraFollowPosCushionZStart_s, "CameraFollowPosCushionZStart");
    getStaticParam(&mCameraFollowPosCushionZWheelie_s, "CameraFollowPosCushionZWheelie");
    getStaticParam(&mCFPCZCushionUp_s, "CFPCZCushionUp");
    getStaticParam(&mCFPCZCushionDown_s, "CFPCZCushionDown");
    getStaticParam(&mCamFollowCusChangeTimeStart_s, "CamFollowCusChangeTimeStart");
    getStaticParam(&mCamFollowCusChangeTimeWheelie_s, "CamFollowCusChangeTimeWheelie");
    getStaticParam(&mFovySlow_s, "FovySlow");
    getStaticParam(&mFovyFast_s, "FovyFast");
    getStaticParam(&mFovyStart_s, "FovyStart");
    getStaticParam(&mFovyWheelie_s, "FovyWheelie");
    getStaticParam(&mFovyBaseCushionDown_s, "FovyBaseCushionDown");
    getStaticParam(&mFovyBaseCushionUpNormal_s, "FovyBaseCushionUpNormal");
    getStaticParam(&mFovyBaseCushionUpStart_s, "FovyBaseCushionUpStart");
    getStaticParam(&mFovyBaseCushionUpWheelie_s, "FovyBaseCushionUpWheelie");
    getStaticParam(&mFovyChangeTimeStart_s, "FovyChangeTimeStart");
    getStaticParam(&mFovyChangeTimeWheelie_s, "FovyChangeTimeWheelie");
    getStaticParam(&mIdealRotateVelScaleFactor_s, "IdealRotateVelScaleFactor");
    getStaticParam(&mAgainstIdealRotVelCushion_s, "AgainstIdealRotVelCushion");
    getStaticParam(&mSpeedRateCushion_s, "SpeedRateCushion");
    getStaticParam(&mSwitchingCushionRateLOE_s, "SwitchingCushionRateLOE");
    getStaticParam(&mSideOffsetByleaning_s, "SideOffsetByleaning");
    getStaticParam(&mThresholdAngleDiffCoeff_s, "ThresholdAngleDiffCoeff");
    getStaticParam(&mSpringBackToHardStartTime_s, "SpringBackToHardStartTime");
    getStaticParam(&mSpringBackToHardCushion_s, "SpringBackToHardCushion");
    getStaticParam(&mSpringChangeToSoftStartDistance_s, "SpringChangeToSoftStartDistance");
    getStaticParam(&mSpringChangeToSoftEndDistance_s, "SpringChangeToSoftEndDistance");
}

}  // namespace uking::action
