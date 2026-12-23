#include "Game/Actor/Camera/Action/actionCameraEventAnimFlow.h"

namespace uking::action {

CameraEventAnimFlow::CameraEventAnimFlow(const InitArg& arg) : CameraEventAnimFlowBase(arg) {}

void CameraEventAnimFlow::loadEventParamsImpl_() {
    CameraEventAnimBase::loadEventParamsImpl_();
    getDynamicParam_2(&mTargetActor_d, "TargetActor");
    getDynamicParam_2(&mTargetActorPosReferenceMode_d, "TargetActorPosReferenceMode");
    getDynamicParam_2(&mTargetActorDirReferenceMode_d, "TargetActorDirReferenceMode");
    getDynamicParam_2(&mAccept1FrameDelay_d, "Accept1FrameDelay");
    getDynamicParam(&mActorName_d, "ActorName");
    getDynamicParam(&mUniqueName_d, "UniqueName");
}

const sead::SafeString& CameraEventAnimFlow::getActorName() {
    return mActorName_d;
}

const sead::SafeString& CameraEventAnimFlow::getUniqueName() {
    return mUniqueName_d;
}

bool CameraEventAnimFlow::isAccept1FrameDelay() {
    return *mAccept1FrameDelay_d;
}

s32 CameraEventAnimFlow::getTargetActor() {
    return mTargetActor;
}

void CameraEventAnimFlow::initTargetActor() {
    const s32 target_actor = *mTargetActor_d;
    mTargetActor = target_actor >= -1 && target_actor < 4 ? target_actor : -1;
}

s32 CameraEventAnimFlow::getTargetActorPosReferenceMode() {
    return mPosReferenceMode;
}

s32 CameraEventAnimFlow::getTargetActorDirReferenceMode() {
    return mDirReferenceMode;
}

}  // namespace uking::action
