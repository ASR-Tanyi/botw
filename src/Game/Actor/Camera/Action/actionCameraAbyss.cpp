#include "Game/Actor/Camera/Action/actionCameraAbyss.h"

namespace uking::action {

CameraAbyss::CameraAbyss(const InitArg& arg) : CameraAction(arg) {}

void CameraAbyss::enterImpl_() {
    CameraAction::enterImpl_();
}

void CameraAbyss::loadParamsImpl_() {
    getStaticParam(&mRadiusMin_s, "RadiusMin");
    getStaticParam(&mFovy_s, "Fovy");
}

}  // namespace uking::action
