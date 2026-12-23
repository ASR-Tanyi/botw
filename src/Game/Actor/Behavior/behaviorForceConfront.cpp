#include "Game/Actor/Behavior/behaviorForceConfront.h"

namespace uking::behavior {

ForceConfront::ForceConfront(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

ForceConfront::~ForceConfront() = default;

bool ForceConfront::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void ForceConfront::enter() {}

void ForceConfront::calc() {}

// FIXME: implement
void ForceConfront::leave() {}

void ForceConfront::loadParams() {}

}  // namespace uking::behavior
