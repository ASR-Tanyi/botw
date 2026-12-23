#include "Game/Actor/Camera/Action/actionCameraEventSavePoint.h"
#include "Game/Actor/Camera/actCamera.h"

namespace uking::action {

CameraEventSavePoint::CameraEventSavePoint(const InitArg& arg) : CameraAction(arg) {}

bool CameraEventSavePoint::oneShot_() {
    const s32 idx = *mSavePoint_s;
    _58 = act::isValidCameraSavePointIdxMaybe(idx) ? idx : 0;
    auto* camera = getCamera();
    if (!camera)
        return false;
    camera->saveSnapshotMaybe(_58);
    return true;
}

void CameraEventSavePoint::loadParamsImpl_() {
    getStaticParam(&mSavePoint_s, "SavePoint");
}

}  // namespace uking::action
