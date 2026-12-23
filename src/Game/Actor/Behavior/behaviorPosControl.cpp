#include "Game/Actor/Behavior/behaviorPosControl.h"

namespace uking::behavior {

PosControl::PosControl(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

PosControl::~PosControl() = default;

bool PosControl::init_(sead::Heap* heap) {
    return true;
}

void PosControl::enter() {}

// FIXME: implement
void PosControl::calc() {}

void PosControl::leave() {}

void PosControl::loadParams() {
    getStaticParam(&mImpulse_s, "Impulse");
}

}  // namespace uking::behavior
