#include "Game/Actor/Camera/Action/actionCameraEventPolarCoord.h"

namespace uking::action {

CameraEventPolarCoord::CameraEventPolarCoord(const InitArg& arg) : CameraEvent(arg) {}

void CameraEventPolarCoord::enterEventImpl_() {
    initParams();
    _8c = 0;
    _90 = false;
    _91 = true;
}

}  // namespace uking::action
