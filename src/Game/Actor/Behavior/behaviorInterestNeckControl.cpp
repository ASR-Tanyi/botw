#include "Game/Actor/Behavior/behaviorInterestNeckControl.h"

namespace uking::behavior {

InterestNeckControl::InterestNeckControl(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

InterestNeckControl::~InterestNeckControl() = default;

// FIXME: implement
bool InterestNeckControl::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void InterestNeckControl::enter() {}

// FIXME: implement
void InterestNeckControl::calc() {}

// FIXME: implement
void InterestNeckControl::leave() {}

void InterestNeckControl::loadParams() {
    getStaticParam(&mIgnorePlayerByTimePass_s, "IgnorePlayerByTimePass");
}

}  // namespace uking::behavior
