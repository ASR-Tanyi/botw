#include "Game/Actor/Behavior/behaviorSwarmPatternHoldHomePos.h"

namespace uking::behavior {

SwarmPatternHoldHomePos::SwarmPatternHoldHomePos(const InitArg& arg) : SwarmPatternBase(arg) {}

SwarmPatternHoldHomePos::~SwarmPatternHoldHomePos() = default;

bool SwarmPatternHoldHomePos::init_(sead::Heap* heap) {
    return SwarmPatternBase::init_(heap);
}

void SwarmPatternHoldHomePos::enter() {
    SwarmPatternBase::enter();
}

void SwarmPatternHoldHomePos::calc() {
    SwarmPatternBase::calc();
}

void SwarmPatternHoldHomePos::leave() {
    SwarmPatternBase::leave();
}

void SwarmPatternHoldHomePos::loadParams() {
    SwarmPatternBase::loadParams();
    getStaticParam(&mRotateType_s, "RotateType");
}

// FIXME: implement
void SwarmPatternHoldHomePos::setSwarmPattern(uking::act::Swarm* swarm, f32 speed) {
    SwarmPatternBase::setSwarmPattern(swarm, speed);
}

}  // namespace uking::behavior
