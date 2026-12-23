#include "Game/Actor/Behavior/behaviorSwarmPatternBase.h"
#include "Game/Actor/actSwarm.h"

namespace uking::behavior {

SwarmPatternBase::SwarmPatternBase(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

SwarmPatternBase::~SwarmPatternBase() = default;

bool SwarmPatternBase::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void SwarmPatternBase::enter() {}

void SwarmPatternBase::calc() {}

// FIXME: implement
void SwarmPatternBase::leave() {}

void SwarmPatternBase::loadParams() {
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mAccRateMin_s, "AccRateMin");
    getStaticParam(&mAccRateMax_s, "AccRateMax");
    getStaticParam(&mIsAutoMove_s, "IsAutoMove");
}

void SwarmPatternBase::setSwarmPattern(uking::act::Swarm* swarm, f32 speed) {
    auto& pattern = swarm->getPattern();
    pattern._8 = 2;
    pattern.type = 3;
    pattern.speed = speed;
}

}  // namespace uking::behavior
