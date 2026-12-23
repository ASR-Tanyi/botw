#include "Game/Actor/Behavior/behaviorSwarmPatternDisc.h"
#include "Game/Actor/actSwarm.h"

namespace uking::behavior {

SwarmPatternDisc::SwarmPatternDisc(const InitArg& arg) : NoisySwarmPattern(arg) {}

SwarmPatternDisc::~SwarmPatternDisc() = default;

bool SwarmPatternDisc::init_(sead::Heap* heap) {
    return NoisySwarmPattern::init_(heap);
}

// FIXME: implement
void SwarmPatternDisc::enter() {}

void SwarmPatternDisc::calc() {
    NoisySwarmPattern::calc();
}

void SwarmPatternDisc::leave() {
    NoisySwarmPattern::leave();
}

void SwarmPatternDisc::loadParams() {
    NoisySwarmPattern::loadParams();
    getStaticParam(&mRadius_s, "Radius");
}

void SwarmPatternDisc::setSwarmPattern(uking::act::Swarm* swarm, f32 speed) {
    swarm->getPattern().type = 5;
    NoisySwarmPattern::setSwarmPattern(swarm, speed);
}

}  // namespace uking::behavior
