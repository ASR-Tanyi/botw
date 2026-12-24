#pragma once

#include <basis/seadTypes.h>

// Parameters that are shared by all cameras.

namespace uking::act {

bool isCameraCollisionLayerMaybe(u32 type, bool* is_last);
f32 getDefaultCameraNearClip();
f32 getDefaultCameraFarClip();
bool sub_7100922070();
bool isCameraTwistDecayDisabled();
s32 getCameraPrepareInitBufferCount();
s32 getEventCameraWaitTimeoutFramesMaybe();
f32 getCameraDistanceClampRecoverRateMaybe();
f32 getCameraPitchLerpRangeMinMaybe();
f32 getCameraPitchLerpRangeMax();
f32 getCameraInputRateFloorAPositiveMaybe();
f32 getCameraInputRateFloorBPositiveMaybe();
f32 getCameraInputRateFloorANegativeMaybe();
f32 getCameraInputRateFloorBNegativeMaybe();
f32 getCameraPadHoldValueMaxMaybe();
f32 getCameraPadHoldValueMinMaybe();
f32 getStickSensitivityRate(s32 sensitivity);
f32 getStickRotSpeedBase();
f32 getCameraStickCurveExponent();
f32 sub_7100922134();
f32 sub_710092213C();
f32 sub_7100922144();
f32 sub_7100922150();
f32 getPlayerAlphaFadeDepthStartMaybe();
f32 getPlayerAlphaFadeDepthEndMaybe();
f32 getPlayerHideDepthThresholdMaybe();
f32 getPlayerAlphaDefaultValue();
bool isPlayerAlphaUpdateDisabledMaybe();
f32 getPlayerCollisionScaleRateMaybe();
f32 getPlayerCollisionScaleOffsetMaybe();
f32 getCameraGfxCollisionRadiusRate();
f32 getCameraGfxCollisionRadiusOffsetMaybe();
f32 getCameraGfxCollisionDepthThreshold();
bool sub_71009221B8();
f32 sub_71009221C0();
f32 sub_71009221C8();
f32 getRiddenHorseCameraHeightOffset();
f32 getRiddenVehicleCameraHeightOffset();
f32 getLynelRideCameraRadiusOffset();
f32 getCameraCollisionDistanceRate();
f32 getCameraCollisionDistanceMargin();
f32 getCameraSphereCastRadiusMargin();
f32 getCameraSphereCastDistanceRangeMaybe();
s32 getCameraSphereCastMaxIterations();
f32 getCameraCollisionInterpRateMaybe();
f32 getCameraCollisionInterpMarginMaybe();
f32 getCameraTooCloseDistance();
bool sub_7100922240();
bool sub_7100922248();
bool sub_7100922250();
bool isCameraTooCloseCheckDisabled();
bool sub_7100922260();
bool isCameraCollisionDebugDrawEnabled();
bool sub_7100922270();
bool sub_7100922278();
f32 getGroundSlopePitchRateUpMaybe();
f32 getGroundSlopePitchRateDownMaybe();
f32 getGroundSlopePitchRateFarUpMaybe();
f32 getGroundSlopePitchRateFarDownMaybe();
f32 getGroundSlopePitchBlendRateMaybe();
f32 getGroundSlopePitchMinMaybe();
f32 getGroundSlopePitchMaxMaybe();
f32 getDropOffCheckForwardDist();
f32 getDropOffCheckDepth();
f32 sub_71009222DC();
f32 sub_71009222E8();
f32 getCameraLockOnFitViewRateH();
f32 getCameraLockOnFitViewRateV();
f32 getCameraLockOnAutoRotationRateMaybe();
f32 getCameraMagneCatchFitViewRateH();
f32 getCameraMagneCatchFitViewRateV();
f32 getCameraMagneCatchRotateRate();
f32 sub_710092233C();
f32 getCameraTailParamRangeMinMaybe();
f32 getCameraTailParamRangeMaxMaybe();
f32 sub_7100922360();
f32 sub_710092236C();
f32 sub_7100922378();
f32 sub_7100922384();
f32 getCameraClimbObjRotateRate();
f32 getCameraClimbObjDistRate();
void setCameraStageInitFlag();
void clearCameraStageInitFlag();
bool isCameraStageInitFlagClear();
bool sub_71009223D8();
bool isMotorcycleCameraLeanEnabledMaybe();
bool sub_71009223E8();
bool sub_71009223F0();
f32 getMotorcycleCameraParamMinMaybe(s32 idx);
f32 getMotorcycleCameraParamMaxMaybe(s32 idx);
f32 getMotorcycleCameraUpOffset();
f32 sub_7100922420();
bool sub_7100922428();

}  // namespace uking::act
