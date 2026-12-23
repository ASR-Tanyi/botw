#include "Game/Actor/Camera/Action/actionCameraEventMovePos.h"

namespace uking::action {

CameraEventMovePos::CameraEventMovePos(const InitArg& arg) : CameraEventMovePosBase(arg) {}

void CameraEventMovePos::loadEventParamsImpl_() {
    CameraEventMovePosBase::loadEventParamsImpl_();
}

bool CameraEventMovePos::isAccept1FrameDelay() {
    return *mAccept1FrameDelay_s;
}

f32 CameraEventMovePos::getPatternFovy(const MovePattern& pattern) {
    return *pattern.fovy;
}

}  // namespace uking::action
