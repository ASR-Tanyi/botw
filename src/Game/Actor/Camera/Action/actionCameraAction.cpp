#include "Game/Actor/Camera/Action/actionCameraAction.h"

namespace uking::action {

CameraAction::CameraAction(const InitArg& arg)
    : ksys::act::ai::Action(arg), act::CameraAccessor(this) {}

bool CameraAction::init_(sead::Heap* heap) {
    mFlags.set(Flag::Changeable);
    return initImpl_(heap);
}

void CameraAction::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void CameraAction::leave_() {
    ksys::act::ai::Action::leave_();
}

void CameraAction::loadParams_() {
    getStaticParam(&mBowFlag_s, "BowFlag");
    loadParamsImpl_();
}

void CameraAction::calc_() {
    ksys::act::ai::Action::calc_();
}

s64 CameraAction::isTalkCamera() {
    return 0;
}

}  // namespace uking::action
