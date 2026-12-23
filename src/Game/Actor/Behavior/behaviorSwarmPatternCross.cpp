#include "Game/Actor/Behavior/behaviorSwarmPatternCross.h"
#include "Game/Actor/actSwarm.h"

namespace uking::behavior {

SwarmPatternCross::SwarmPatternCross(const InitArg& arg) : NoisySwarmPattern(arg) {}

SwarmPatternCross::~SwarmPatternCross() = default;

bool SwarmPatternCross::init_(sead::Heap* heap) {
    return NoisySwarmPattern::init_(heap);
}

// FIXME: implement
void SwarmPatternCross::enter() {}

void SwarmPatternCross::calc() {
    NoisySwarmPattern::calc();
}

void SwarmPatternCross::leave() {
    NoisySwarmPattern::leave();
}

void SwarmPatternCross::loadParams() {
    NoisySwarmPattern::loadParams();
    getStaticParam(&mWidth_s, "Width");
}

void SwarmPatternCross::setSwarmPattern(uking::act::Swarm* swarm, f32 speed) {
    swarm->getPattern().type = 5;
    NoisySwarmPattern::setSwarmPattern(swarm, speed);
}

}  // namespace uking::behavior
