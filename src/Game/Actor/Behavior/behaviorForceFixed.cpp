#include "Game/Actor/Behavior/behaviorForceFixed.h"

namespace uking::behavior {

ForceFixed::ForceFixed(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

ForceFixed::~ForceFixed() = default;

bool ForceFixed::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void ForceFixed::enter() {}

// FIXME: implement
void ForceFixed::calc() {}

// FIXME: implement
void ForceFixed::leave() {}

void ForceFixed::loadParams() {}

}  // namespace uking::behavior
