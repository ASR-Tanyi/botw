#include "Game/Actor/Camera/Action/actionCameraEventPolarCoord.h"

namespace uking::action {

CameraEventPolarCoord::CameraEventPolarCoord(const InitArg& arg) : CameraEvent(arg) {}

void CameraEventPolarCoord::enterEventImpl_() {
    CameraEvent::enterEventImpl_();
}

}  // namespace uking::action
