#include "Game/Actor/Camera/AI/aiCameraAI.h"

namespace uking::ai {

CameraAI::CameraAI(const InitArg& arg) : ksys::act::ai::Ai(arg), act::CameraAccessor(this) {}

bool CameraAI::init_(sead::Heap* heap) {
    mFlags.set(Flag::Changeable);
    return initImpl_(heap);
}

void CameraAI::enter_(ksys::act::ai::InlineParamPack* params) {
    enterImpl_(params);
}

void CameraAI::calc_() {
    calcImpl_();
}

void CameraAI::leave_() {
    leaveImpl_();
}

void CameraAI::loadParams_() {
    loadParamsImpl_();
}

}  // namespace uking::ai
