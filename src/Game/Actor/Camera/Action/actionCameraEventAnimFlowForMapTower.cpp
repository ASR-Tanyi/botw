#include "Game/Actor/Camera/Action/actionCameraEventAnimFlowForMapTower.h"

namespace uking::action {

CameraEventAnimFlowForMapTower::CameraEventAnimFlowForMapTower(const InitArg& arg)
    : CameraEventAnimFlow(arg) {}

void CameraEventAnimFlowForMapTower::getSceneName(sead::BufferedSafeString* name) {
    CameraEventAnimFlow::getSceneName(name);
}

}  // namespace uking::action
