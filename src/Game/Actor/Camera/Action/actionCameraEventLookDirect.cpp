#include "Game/Actor/Camera/Action/actionCameraEventLookDirect.h"

namespace uking::action {

CameraEventLookDirect::CameraEventLookDirect(const InitArg& arg) : CameraEventLookBase(arg) {}

void CameraEventLookDirect::loadEventParamsImpl_() {
    CameraEventLookBase::loadEventParamsImpl_();
    getDynamicParam_2(&mPosX_d, "PosX");
    getDynamicParam_2(&mPosY_d, "PosY");
    getDynamicParam_2(&mPosZ_d, "PosZ");
    getDynamicParam_2(&mDirX_d, "DirX");
    getDynamicParam_2(&mDirY_d, "DirY");
    getDynamicParam_2(&mDirZ_d, "DirZ");
}

}  // namespace uking::action
