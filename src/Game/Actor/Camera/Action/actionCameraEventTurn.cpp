#include "Game/Actor/Camera/Action/actionCameraEventTurn.h"

namespace uking::action {

CameraEventTurn::CameraEventTurn(const InitArg& arg) : CameraEvent(arg) {}

void CameraEventTurn::enterEventImpl_() {
    CameraEvent::enterEventImpl_();
}

void CameraEventTurn::loadEventParamsImpl_() {
    getDynamicParam_2(&mReviseModeRunning_d, "ReviseModeRunning");
    getDynamicParam_2(&mPosX_d, "PosX");
    getDynamicParam_2(&mPosY_d, "PosY");
    getDynamicParam_2(&mPosZ_d, "PosZ");
    getDynamicParam_2(&mCount_d, "Count");
    getDynamicParam_2(&mCushion_d, "Cushion");
}

}  // namespace uking::action
