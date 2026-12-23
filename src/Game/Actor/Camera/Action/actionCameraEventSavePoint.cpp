#include "Game/Actor/Camera/Action/actionCameraEventSavePoint.h"

namespace uking::action {

CameraEventSavePoint::CameraEventSavePoint(const InitArg& arg) : CameraAction(arg) {}

bool CameraEventSavePoint::oneShot_() {
    return CameraAction::oneShot_();
}

void CameraEventSavePoint::loadParamsImpl_() {
    getStaticParam(&mSavePoint_s, "SavePoint");
}

}  // namespace uking::action
