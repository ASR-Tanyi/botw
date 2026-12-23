#include "Game/Actor/Behavior/behaviorGelDisableEyeControl.h"

namespace uking::behavior {

GelDisableEyeControl::GelDisableEyeControl(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

GelDisableEyeControl::~GelDisableEyeControl() = default;

bool GelDisableEyeControl::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void GelDisableEyeControl::enter() {}

void GelDisableEyeControl::calc() {}

// FIXME: implement
void GelDisableEyeControl::leave() {}

void GelDisableEyeControl::loadParams() {
    getStaticParam(&mIsImmediate_s, "IsImmediate");
}

}  // namespace uking::behavior
