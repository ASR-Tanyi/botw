#include "Game/Actor/Behavior/behaviorSwarmPatternDoubleRing.h"
#include "Game/Actor/actSwarm.h"

namespace uking::behavior {

SwarmPatternDoubleRing::SwarmPatternDoubleRing(const InitArg& arg) : NoisySwarmPattern(arg) {}

SwarmPatternDoubleRing::~SwarmPatternDoubleRing() = default;

bool SwarmPatternDoubleRing::init_(sead::Heap* heap) {
    return NoisySwarmPattern::init_(heap);
}

// FIXME: implement
void SwarmPatternDoubleRing::enter() {}

void SwarmPatternDoubleRing::calc() {
    NoisySwarmPattern::calc();
}

void SwarmPatternDoubleRing::leave() {
    NoisySwarmPattern::leave();
}

void SwarmPatternDoubleRing::loadParams() {
    NoisySwarmPattern::loadParams();
    getStaticParam(&mRadius_s, "Radius");
    getStaticParam(&mCenterOffsetHalf_s, "CenterOffsetHalf");
}

void SwarmPatternDoubleRing::setSwarmPattern(uking::act::Swarm* swarm, f32 speed) {
    swarm->getPattern().type = 5;
    NoisySwarmPattern::setSwarmPattern(swarm, speed);
}

}  // namespace uking::behavior
