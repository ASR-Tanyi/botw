#include "Game/Actor/Camera/Action/actionCameraEventAnimBase.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

CameraEventAnimBase::CameraEventAnimBase(const InitArg& arg) : CameraEvent(arg) {}

bool CameraEventAnimBase::handleMessage_(const ksys::Message* message) {
    if (!message)
        return true;
    if (message->getType() != ksys::MessageType(0x8800007))
        return false;

    resolveTargetActorLink();
    if (_90 == 2)
        updateTargetActorMtx();
    return true;
}

void CameraEventAnimBase::loadEventParamsImpl_() {
    getDynamicParam(&mSceneName_d, "SceneName");
    getDynamicParam(&mCameraName_d, "CameraName");
    getDynamicParam_2(&mStartFrame_d, "StartFrame");
    getDynamicParam_2(&mEndFrame_d, "EndFrame");
    getDynamicParam_2(&mDOFStartFrame_d, "DOFStartFrame");
    getDynamicParam_2(&mFocalLength_d, "FocalLength");
    getDynamicParam_2(&mAperture_d, "Aperture");
    getDynamicParam_2(&mDOFBlurStart_d, "DOFBlurStart");
    getDynamicParam_2(&mDOFEndFrame_d, "DOFEndFrame");
    getDynamicParam_2(&mFocalLengthEnd_d, "FocalLengthEnd");
    getDynamicParam_2(&mApertureEnd_d, "ApertureEnd");
    getDynamicParam_2(&mDOFBlurEnd_d, "DOFBlurEnd");
    getDynamicParam_2(&mOverwriteAtDist_d, "OverwriteAtDist");
    getDynamicParam_2(&mInterpolateCount_d, "InterpolateCount");
    getDynamicParam_2(&mDOFUse_d, "DOFUse");
    getDynamicParam_2(&mOverwriteAt_d, "OverwriteAt");
    getDynamicParam_2(&mBgCheck_d, "BgCheck");
}

bool CameraEventAnimBase::isAccept1FrameDelay() {
    return false;
}

const sead::SafeString& CameraEventAnimBase::getActorName() {
    return sead::SafeString::cEmptyString;
}

const sead::SafeString& CameraEventAnimBase::getUniqueName() {
    return sead::SafeString::cEmptyString;
}

void CameraEventAnimBase::onTargetActorFound(const ksys::act::ActorLinkConstDataAccess* accessor) {
    if (accessor && accessor->hasProc()) {
        accessor->linkAcquire(&_50);
        _90 = 2;
    }
}

}  // namespace uking::action
