#include "Game/Actor/Camera/Action/actionCameraEventMultiTalk.h"

namespace uking::action {

CameraEventMultiTalk::CameraEventMultiTalk(const InitArg& arg) : CameraEvent(arg), mTargets() {}

void CameraEventMultiTalk::enterEventImpl_() {
    CameraEvent::enterEventImpl_();
}

}  // namespace uking::action
