#include "Game/Actor/Behavior/behaviorNoisySwarmPattern.h"
#include "Game/Actor/actSwarm.h"

namespace uking::behavior {

NoisySwarmPattern::NoisySwarmPattern(const InitArg& arg) : SwarmPatternBase(arg) {}

NoisySwarmPattern::~NoisySwarmPattern() = default;

bool NoisySwarmPattern::init_(sead::Heap* heap) {
    return SwarmPatternBase::init_(heap);
}

void NoisySwarmPattern::enter() {
    SwarmPatternBase::enter();
}

void NoisySwarmPattern::calc() {
    SwarmPatternBase::calc();
}

void NoisySwarmPattern::leave() {
    SwarmPatternBase::leave();
}

void NoisySwarmPattern::loadParams() {
    SwarmPatternBase::loadParams();
    getStaticParam(&mNoiseMax_s, "NoiseMax");
}

void NoisySwarmPattern::setSwarmPattern(uking::act::Swarm* swarm, f32 speed) {
    auto& pattern = swarm->getPattern();
    pattern._8 = 3;
    pattern.speed = speed;
    pattern.noise = *mNoiseMax_s;
}

}  // namespace uking::behavior
