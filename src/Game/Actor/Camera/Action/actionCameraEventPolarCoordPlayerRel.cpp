#include "Game/Actor/Camera/Action/actionCameraEventPolarCoordPlayerRel.h"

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

}  // namespace uking::action
