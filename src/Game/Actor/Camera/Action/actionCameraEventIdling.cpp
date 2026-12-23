#include "Game/Actor/Camera/Action/actionCameraEventIdling.h"

namespace uking::action {

CameraEventIdling::CameraEventIdling(const InitArg& arg) : CameraEvent(arg) {}

void CameraEventIdling::enterEventImpl_() {
    CameraEvent::enterEventImpl_();
}

}  // namespace uking::action
