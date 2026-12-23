#include "Game/Actor/Behavior/behaviorSwarmPatternBeeAttack.h"

namespace uking::behavior {

SwarmPatternBeeAttack::SwarmPatternBeeAttack(const InitArg& arg) : NoisySwarmPattern(arg) {}

SwarmPatternBeeAttack::~SwarmPatternBeeAttack() = default;

bool SwarmPatternBeeAttack::init_(sead::Heap* heap) {
    return NoisySwarmPattern::init_(heap);
}

void SwarmPatternBeeAttack::enter() {
    NoisySwarmPattern::enter();
}

// FIXME: implement
void SwarmPatternBeeAttack::calc() {}

void SwarmPatternBeeAttack::leave() {
    NoisySwarmPattern::leave();
}

void SwarmPatternBeeAttack::loadParams() {
    NoisySwarmPattern::loadParams();
    getStaticParam(&mDepth_s, "Depth");
    getStaticParam(&mWidth_s, "Width");
}

// FIXME: implement
void SwarmPatternBeeAttack::setSwarmPattern(uking::act::Swarm* swarm, f32 speed) {
    SwarmPatternBase::setSwarmPattern(swarm, speed);
}

}  // namespace uking::behavior
