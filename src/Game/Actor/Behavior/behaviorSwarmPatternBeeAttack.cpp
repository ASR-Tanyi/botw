#include "Game/Actor/Behavior/behaviorSwarmPatternBeeAttack.h"
#include "Game/Actor/actSwarm.h"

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

void SwarmPatternBeeAttack::setSwarmPattern(uking::act::Swarm* swarm, f32 speed) {
    swarm->getPattern().type = 7;
    NoisySwarmPattern::setSwarmPattern(swarm, speed);
}

}  // namespace uking::behavior
