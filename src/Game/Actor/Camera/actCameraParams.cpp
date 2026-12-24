#include "Game/Actor/Camera/actCameraParams.h"

namespace uking::act {

// These were probably adjustable in debug builds. They are volatile because the compiler would
// treat them as constants otherwise.
static volatile f32 sCameraDistanceClampRecoverRateMaybe = 0.28f;
static volatile f32 sCameraPitchLerpRangeMinMaybe = -80.0f;
static volatile f32 sCameraPitchLerpRangeMax = 0.0f;
static volatile f32 sCameraInputRateFloorAPositiveMaybe = 0.4f;
static volatile f32 sCameraInputRateFloorBPositiveMaybe = 0.2f;
static volatile f32 sCameraInputRateFloorANegativeMaybe = 0.5f;
static volatile f32 sCameraInputRateFloorBNegativeMaybe = 0.4f;
static volatile f32 sCameraPadHoldValueMaxMaybe = 45.0f;
static volatile f32 sCameraPadHoldValueMinMaybe = 15.0f;
static volatile f32 s_7102474178 = 30.0f;
static volatile f32 sCameraLockOnFitViewRateH = 0.6f;
static volatile f32 sCameraLockOnFitViewRateV = 0.8f;
static volatile f32 sCameraLockOnAutoRotationRateMaybe = 0.1f;
static volatile f32 sCameraMagneCatchFitViewRateH = 0.6f;
static volatile f32 sCameraMagneCatchFitViewRateV = 0.9f;
static volatile f32 sCameraMagneCatchRotateRate = 0.02f;
static volatile f32 s_71025D24CC = 0.0f;
static volatile f32 sCameraTailParamRangeMinMaybe = 0.08f;
static volatile f32 sCameraTailParamRangeMaxMaybe = 0.2f;
static volatile f32 s_710247419C = 0.1f;
static volatile f32 s_71024741A0 = 0.6f;

static bool sIsStageInit;

bool isCameraCollisionLayerMaybe(u32 type, bool* is_last) {
    if (type > 5)
        return false;
    if (is_last)
        *is_last = type == 5;
    return true;
}

f32 getDefaultCameraNearClip() {
    return 0.1f;
}

f32 getDefaultCameraFarClip() {
    return 25000.0f;
}

bool sub_7100922070() {
    return false;
}

bool isCameraTwistDecayDisabled() {
    return false;
}

s32 getCameraPrepareInitBufferCount() {
    return 16;
}

s32 getEventCameraWaitTimeoutFramesMaybe() {
    return 90;
}

f32 getCameraDistanceClampRecoverRateMaybe() {
    return sCameraDistanceClampRecoverRateMaybe;
}

f32 getCameraPitchLerpRangeMinMaybe() {
    return sCameraPitchLerpRangeMinMaybe;
}

f32 getCameraPitchLerpRangeMax() {
    return sCameraPitchLerpRangeMax;
}

f32 getCameraInputRateFloorAPositiveMaybe() {
    return sCameraInputRateFloorAPositiveMaybe;
}

f32 getCameraInputRateFloorBPositiveMaybe() {
    return sCameraInputRateFloorBPositiveMaybe;
}

f32 getCameraInputRateFloorANegativeMaybe() {
    return sCameraInputRateFloorANegativeMaybe;
}

f32 getCameraInputRateFloorBNegativeMaybe() {
    return sCameraInputRateFloorBNegativeMaybe;
}

f32 getCameraPadHoldValueMaxMaybe() {
    return sCameraPadHoldValueMaxMaybe;
}

f32 getCameraPadHoldValueMinMaybe() {
    return sCameraPadHoldValueMinMaybe;
}

f32 getStickSensitivityRate(s32 sensitivity) {
    static constexpr f32 cRates[] = {0.8f, 1.2f, 1.6f, 2.0f, 2.4f};
    if (u32(sensitivity) < 5)
        return cRates[sensitivity];
    return 1.6f;
}

f32 getStickRotSpeedBase() {
    return 1.78f;
}

f32 getCameraStickCurveExponent() {
    return 2.0f;
}

f32 sub_7100922134() {
    return 1.125f;
}

f32 sub_710092213C() {
    return 0.5f;
}

f32 sub_7100922144() {
    return 0.7f;
}

f32 sub_7100922150() {
    return 2.9f;
}

f32 getPlayerAlphaFadeDepthStartMaybe() {
    return 0.25f;
}

f32 getPlayerAlphaFadeDepthEndMaybe() {
    return 0.4f;
}

f32 getPlayerHideDepthThresholdMaybe() {
    return 0.25f;
}

f32 getPlayerAlphaDefaultValue() {
    return 10.0f;
}

bool isPlayerAlphaUpdateDisabledMaybe() {
    return false;
}

f32 getPlayerCollisionScaleRateMaybe() {
    return 0.005f;
}

f32 getPlayerCollisionScaleOffsetMaybe() {
    return 0.0f;
}

f32 getCameraGfxCollisionRadiusRate() {
    return 0.023f;
}

f32 getCameraGfxCollisionRadiusOffsetMaybe() {
    return 0.0f;
}

f32 getCameraGfxCollisionDepthThreshold() {
    return 5.0f;
}

bool sub_71009221B8() {
    return false;
}

f32 sub_71009221C0() {
    return 0.5f;
}

f32 sub_71009221C8() {
    return 0.005f;
}

f32 getRiddenHorseCameraHeightOffset() {
    return 1.0f;
}

f32 getRiddenVehicleCameraHeightOffset() {
    return -1.5f;
}

f32 getLynelRideCameraRadiusOffset() {
    return 5.0f;
}

f32 getCameraCollisionDistanceRate() {
    return 0.1f;
}

f32 getCameraCollisionDistanceMargin() {
    return 0.01f;
}

f32 getCameraSphereCastRadiusMargin() {
    return 1.0f;
}

f32 getCameraSphereCastDistanceRangeMaybe() {
    return 8.0f;
}

s32 getCameraSphereCastMaxIterations() {
    return 10;
}

f32 getCameraCollisionInterpRateMaybe() {
    return 0.1f;
}

f32 getCameraCollisionInterpMarginMaybe() {
    return 0.025f;
}

f32 getCameraTooCloseDistance() {
    return 0.17f;
}

bool sub_7100922240() {
    return false;
}

bool sub_7100922248() {
    return false;
}

bool sub_7100922250() {
    return false;
}

bool isCameraTooCloseCheckDisabled() {
    return true;
}

bool sub_7100922260() {
    return false;
}

bool isCameraCollisionDebugDrawEnabled() {
    return false;
}

bool sub_7100922270() {
    return false;
}

bool sub_7100922278() {
    return false;
}

f32 getGroundSlopePitchRateUpMaybe() {
    return 0.4f;
}

f32 getGroundSlopePitchRateDownMaybe() {
    return 0.9f;
}

f32 getGroundSlopePitchRateFarUpMaybe() {
    return 0.2f;
}

f32 getGroundSlopePitchRateFarDownMaybe() {
    return 0.7f;
}

f32 getGroundSlopePitchBlendRateMaybe() {
    return 0.3f;
}

f32 getGroundSlopePitchMinMaybe() {
    return -30.0f;
}

f32 getGroundSlopePitchMaxMaybe() {
    return 30.0f;
}

f32 getDropOffCheckForwardDist() {
    return 2.0f;
}

f32 getDropOffCheckDepth() {
    return 3.5f;
}

f32 sub_71009222DC() {
    return s_7102474178;
}

f32 sub_71009222E8() {
    return 50.0f;
}

f32 getCameraLockOnFitViewRateH() {
    return sCameraLockOnFitViewRateH;
}

f32 getCameraLockOnFitViewRateV() {
    return sCameraLockOnFitViewRateV;
}

f32 getCameraLockOnAutoRotationRateMaybe() {
    return sCameraLockOnAutoRotationRateMaybe;
}

f32 getCameraMagneCatchFitViewRateH() {
    return sCameraMagneCatchFitViewRateH;
}

f32 getCameraMagneCatchFitViewRateV() {
    return sCameraMagneCatchFitViewRateV;
}

f32 getCameraMagneCatchRotateRate() {
    return sCameraMagneCatchRotateRate;
}

f32 sub_710092233C() {
    return s_71025D24CC;
}

f32 getCameraTailParamRangeMinMaybe() {
    return sCameraTailParamRangeMinMaybe;
}

f32 getCameraTailParamRangeMaxMaybe() {
    return sCameraTailParamRangeMaxMaybe;
}

f32 sub_7100922360() {
    return s_710247419C;
}

f32 sub_710092236C() {
    return s_71024741A0;
}

f32 sub_7100922378() {
    return 1.4f;
}

f32 sub_7100922384() {
    return 0.01f;
}

f32 getCameraClimbObjRotateRate() {
    return 0.2f;
}

f32 getCameraClimbObjDistRate() {
    return 0.6f;
}

void setCameraStageInitFlag() {
    sIsStageInit = true;
}

void clearCameraStageInitFlag() {
    sIsStageInit = false;
}

bool isCameraStageInitFlagClear() {
    return !sIsStageInit;
}

bool sub_71009223D8() {
    return false;
}

bool isMotorcycleCameraLeanEnabledMaybe() {
    return false;
}

bool sub_71009223E8() {
    return false;
}

bool sub_71009223F0() {
    return false;
}

f32 getMotorcycleCameraParamMinMaybe(s32 idx) {
    static constexpr f32 cParams[] = {40.0f, 2.0f, 2.0f, 50.0f, 2.0f, 30.0f, 2.0f};
    return cParams[idx];
}

f32 getMotorcycleCameraParamMaxMaybe(s32 idx) {
    static constexpr f32 cParams[] = {60.0f, 0.7f, 3.0f, 50.0f, 1.2f};
    return cParams[idx];
}

f32 getMotorcycleCameraUpOffset() {
    return 1.5f;
}

f32 sub_7100922420() {
    return 30.0f;
}

bool sub_7100922428() {
    return true;
}

}  // namespace uking::act
