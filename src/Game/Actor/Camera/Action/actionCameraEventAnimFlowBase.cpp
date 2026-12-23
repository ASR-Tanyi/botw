#include "Game/Actor/Camera/Action/actionCameraEventAnimFlowBase.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

CameraEventAnimFlowBase::CameraEventAnimFlowBase(const InitArg& arg) : CameraEventAnimBase(arg) {}

void CameraEventAnimFlowBase::resetElapsedTime() {
    mTimer = 0;
}

void CameraEventAnimFlowBase::updateElapsedTime() {
    ksys::Timer::update(&mTimer, 1.0f);
}

f32 CameraEventAnimFlowBase::getElapsedTime() {
    return mTimer;
}

}  // namespace uking::action
