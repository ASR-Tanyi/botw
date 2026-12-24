#include "Game/Actor/Camera/AI/aiCameraGameRoot.h"
#include "Game/Actor/Camera/actCamera.h"

namespace uking::ai {

CameraGameRoot::CameraGameRoot(const InitArg& arg) : CameraAI(arg) {}

void CameraGameRoot::calcImpl_() {
    auto* camera = getCamera();
    if (!camera)
        return;
    if (camera->getControlBlock().getFlags().isOffAll(act::CameraControlFlags::NoCalc))
        return;
    if (!getCurrentChild())
        changeChild("ルートAI");
}

}  // namespace uking::ai
