#include "Game/Actor/Camera/Action/actionCameraEventPolarCoordPlayerRel.h"
#include <math/seadMathCalcCommon.h>
#include "Game/Actor/Camera/actCamera.h"

namespace uking::action {

CameraEventPolarCoordPlayerRel::CameraEventPolarCoordPlayerRel(const InitArg& arg)
    : CameraEventPolarCoordPlayer(arg) {}

void CameraEventPolarCoordPlayerRel::loadEventParamsImpl_() {
    getDynamicParam_2(&mOtherActor_d, "OtherActor");
    getDynamicParam_2(&mAtCalcMode_d, "AtCalcMode");
    getDynamicParam_2(&mFovyCalcMode_d, "FovyCalcMode");
    getDynamicParam_2(&mReviseMode_d, "ReviseMode");
    getDynamicParam_2(&mActorIgnoringCollision_d, "ActorIgnoringCollision");
    getDynamicParam_2(&mLatOffset_d, "LatOffset");
    getDynamicParam_2(&mLngOffset_d, "LngOffset");
    getDynamicParam_2(&mRadiusOffset_d, "RadiusOffset");
    getDynamicParam_2(&mFovyParam_d, "FovyParam");
    getDynamicParam_2(&mTime_d, "Time");
    getDynamicParam_2(&mReverseOrder_d, "ReverseOrder");
    getDynamicParam(&mActorNameForOtherActor_d, "ActorNameForOtherActor");
    getDynamicParam(&mUniqueNameForOtherActor_d, "UniqueNameForOtherActor");
    getDynamicParam_2(&mAtParam_d, "AtParam");
}

void CameraEventPolarCoordPlayerRel::updateTargetActors() {
    _1f0.update();
    CameraEventPolarCoordPlayer::updateTargetActors();
}

void CameraEventPolarCoordPlayerRel::applyReviseModeMaybe() {
    auto* camera = getCamera();
    if (!camera)
        return;
    switch (_1e8) {
    case 0:
        camera->getFlags1078().set(2);
        break;
    case 2:
        camera->getFlags1078().set(1);
        break;
    }
}

f32 CameraEventPolarCoordPlayerRel::getLatitude() {
    return act::clampLatitudeDeg(*mLatOffset_d);
}

f32 CameraEventPolarCoordPlayerRel::getRadius() {
    return act::clampMinDistanceMaybe(*mRadiusOffset_d);
}

f32 CameraEventPolarCoordPlayerRel::getFovy() {
    f32 fovy = sead::Mathf::deg2rad(*mFovyParam_d);
    if (_1e4 == 0) {
        if (auto* camera = getCameraActor())
            fovy += camera->getState().fovy;
    }
    return act::clampFovyRad(fovy);
}

bool CameraEventPolarCoordPlayerRel::isInstant() {
    return *mTime_d <= 0;
}

f32 CameraEventPolarCoordPlayerRel::getRemainingRate() {
    return 1.0f - _1f0.mValue;
}

s32 CameraEventPolarCoordPlayerRel::getIgnoreCollisionActorIdx() {
    if (*mActorIgnoringCollision_d == 0)
        return !*mReverseOrder_d;
    return -1;
}

void CameraEventPolarCoordPlayerRel::getFirstActorPos(sead::Vector3f* pos) {
    mTargetMtxs[0].getTranslation(*pos);
}

void CameraEventPolarCoordPlayerRel::getSecondActorPos(sead::Vector3f* pos) {
    mTargetMtxs[1].getTranslation(*pos);
}

}  // namespace uking::action
