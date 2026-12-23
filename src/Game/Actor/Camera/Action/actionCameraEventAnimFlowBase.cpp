#include "Game/Actor/Camera/Action/actionCameraEventAnimFlowBase.h"

namespace uking::action {

CameraEventAnimFlowBase::CameraEventAnimFlowBase(const InitArg& arg) : CameraEventAnimBase(arg) {}

void CameraEventAnimFlowBase::resetElapsedTime() {
    CameraEventAnimBase::resetElapsedTime();
}

}  // namespace uking::action
