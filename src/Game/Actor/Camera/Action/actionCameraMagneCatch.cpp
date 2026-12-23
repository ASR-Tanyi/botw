#include "Game/Actor/Camera/Action/actionCameraMagneCatch.h"

namespace uking::action {

CameraMagneCatch::CameraMagneCatch(const InitArg& arg) : CameraTrackBase(arg) {}

bool CameraMagneCatch::initTrackImpl_(sead::Heap* heap) {
    return CameraTrackBase::initTrackImpl_(heap);
}

f32 CameraMagneCatch::getFitViewRateH() {
    return act::getCameraMagneCatchFitViewRateH();
}

f32 CameraMagneCatch::getFitViewRateV() {
    return act::getCameraMagneCatchFitViewRateV();
}

bool CameraMagneCatch::isValidCandidateIdx(s32 idx) {
    return u32(idx) < 3;
}

}  // namespace uking::action
