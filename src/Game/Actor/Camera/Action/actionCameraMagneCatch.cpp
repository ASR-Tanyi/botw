#include "Game/Actor/Camera/Action/actionCameraMagneCatch.h"

namespace uking::action {

CameraMagneCatch::CameraMagneCatch(const InitArg& arg) : CameraTrackBase(arg) {}

bool CameraMagneCatch::initTrackImpl_(sead::Heap* heap) {
    return CameraTrackBase::initTrackImpl_(heap);
}

}  // namespace uking::action
