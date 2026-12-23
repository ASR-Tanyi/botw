#include "Game/Actor/Behavior/behaviorCloseEye.h"

namespace uking::behavior {

CloseEye::CloseEye(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

CloseEye::~CloseEye() = default;

bool CloseEye::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void CloseEye::enter() {}

void CloseEye::calc() {}

// FIXME: implement
void CloseEye::leave() {}

void CloseEye::loadParams() {
    getStaticParam(&mLeftEyeLidName_s, "LeftEyeLidName");
    getStaticParam(&mRightEyeLidName_s, "RightEyeLidName");
    getStaticParam(&mCloseOffset_s, "CloseOffset");
}

}  // namespace uking::behavior
