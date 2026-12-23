#include "Game/Actor/Behavior/behaviorForceFallCliffEdgeChanger.h"

namespace uking::behavior {

ForceFallCliffEdgeChanger::ForceFallCliffEdgeChanger(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

ForceFallCliffEdgeChanger::~ForceFallCliffEdgeChanger() = default;

bool ForceFallCliffEdgeChanger::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void ForceFallCliffEdgeChanger::enter() {}

void ForceFallCliffEdgeChanger::calc() {}

// FIXME: implement
void ForceFallCliffEdgeChanger::leave() {}

void ForceFallCliffEdgeChanger::loadParams() {
    getStaticParam(&mState_s, "State");
}

}  // namespace uking::behavior
