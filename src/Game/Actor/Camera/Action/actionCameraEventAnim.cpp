#include "Game/Actor/Camera/Action/actionCameraEventAnim.h"

namespace uking::action {

CameraEventAnim::CameraEventAnim(const InitArg& arg) : CameraEventAnimBase(arg) {}

void CameraEventAnim::loadEventParamsImpl_() {
    CameraEventAnimBase::loadEventParamsImpl_();
    getDynamicParam_2(&mClipIndex_d, "ClipIndex");
    getDynamicParam_2(&mTargetActor_d, "TargetActor");
    getDynamicParam_2(&mTargetActorPosReferenceMode_d, "TargetActorPosReferenceMode");
    getDynamicParam_2(&mTargetActorDirReferenceMode_d, "TargetActorDirReferenceMode");
    getDynamicParam_2(&mAccept1FrameDelay_d, "Accept1FrameDelay");
    getDynamicParam(&mActorName_d, "ActorName");
    getDynamicParam(&mUniqueName_d, "UniqueName");
}

const sead::SafeString& CameraEventAnim::getActorName() {
    return mActorName_d;
}

const sead::SafeString& CameraEventAnim::getUniqueName() {
    return mUniqueName_d;
}

bool CameraEventAnim::isAccept1FrameDelay() {
    return *mAccept1FrameDelay_d;
}

}  // namespace uking::action
