#include "Game/Actor/Behavior/behaviorDieEye.h"

namespace uking::behavior {

DieEye::DieEye(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

DieEye::~DieEye() = default;

bool DieEye::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void DieEye::enter() {}

void DieEye::calc() {}

// FIXME: implement
void DieEye::leave() {}

void DieEye::loadParams() {
    getStaticParam(&mLeftEyeLidName_s, "LeftEyeLidName");
    getStaticParam(&mRightEyeLidName_s, "RightEyeLidName");
    getStaticParam(&mCloseOffset_s, "CloseOffset");
}

}  // namespace uking::behavior
