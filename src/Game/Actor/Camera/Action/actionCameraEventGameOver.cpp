#include "Game/Actor/Camera/Action/actionCameraEventGameOver.h"

namespace uking::action {

CameraEventGameOver::CameraEventGameOver(const InitArg& arg) : CameraEvent(arg) {}

void CameraEventGameOver::enterEventImpl_() {
    CameraEvent::enterEventImpl_();
}

void CameraEventGameOver::loadEventParamsImpl_() {
    getStaticParam(&mLat_s, "Lat");
    getStaticParam(&mRadius_s, "Radius");
    getStaticParam(&mOffsetY_s, "OffsetY");
    getStaticParam(&mFovy_s, "Fovy");
    getStaticParam(&mCount_s, "Count");
}

}  // namespace uking::action
