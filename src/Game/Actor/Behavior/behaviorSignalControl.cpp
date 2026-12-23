#include "Game/Actor/Behavior/behaviorSignalControl.h"

namespace uking::behavior {

SignalControl::SignalControl(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

SignalControl::~SignalControl() = default;

bool SignalControl::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void SignalControl::enter() {}

void SignalControl::calc() {}

// FIXME: implement
void SignalControl::leave() {}

void SignalControl::loadParams() {
    getStaticParam(&mSignalType_s, "SignalType");
    getStaticParam(&mIsOnOnEnter_s, "IsOnOnEnter");
    getStaticParam(&mIsReverseOnLeave_s, "IsReverseOnLeave");
}

}  // namespace uking::behavior
