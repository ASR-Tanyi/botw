#include "Game/Actor/Camera/Action/actionCameraEventMovePosFlow.h"
#include <math/seadMathCalcCommon.h>

namespace uking::action {

CameraEventMovePosFlow::CameraEventMovePosFlow(const InitArg& arg) : CameraEventMovePosBase(arg) {}

void CameraEventMovePosFlow::loadEventParamsImpl_() {
    CameraEventMovePosBase::loadEventParamsImpl_();
}

bool CameraEventMovePosFlow::isAccept1FrameDelay() {
    return *mAccept1FrameDelay_d;
}

f32 CameraEventMovePosFlow::getPatternFovy(const MovePattern& pattern) {
    return sead::Mathf::deg2rad(*pattern.fovy);
}

}  // namespace uking::action
