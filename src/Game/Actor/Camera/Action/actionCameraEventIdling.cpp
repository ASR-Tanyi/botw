#include "Game/Actor/Camera/Action/actionCameraEventIdling.h"
#include "Game/Actor/Camera/actCamera.h"

namespace uking::action {

CameraEventIdling::CameraEventIdling(const InitArg& arg) : CameraEvent(arg) {}

void CameraEventIdling::enterEventImpl_() {
    setFinished();
}

}  // namespace uking::action
