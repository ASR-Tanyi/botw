#include "Game/Actor/Behavior/behaviorSwarmPatternMovingSphere.h"
#include "Game/Actor/actSwarm.h"

namespace uking::behavior {

SwarmPatternMovingSphere::SwarmPatternMovingSphere(const InitArg& arg) : SwarmPatternBase(arg) {}

SwarmPatternMovingSphere::~SwarmPatternMovingSphere() = default;

bool SwarmPatternMovingSphere::init_(sead::Heap* heap) {
    return SwarmPatternBase::init_(heap);
}

// FIXME: implement
void SwarmPatternMovingSphere::enter() {}

// FIXME: implement
void SwarmPatternMovingSphere::calc() {}

// FIXME: implement
void SwarmPatternMovingSphere::leave() {}

void SwarmPatternMovingSphere::loadParams() {
    SwarmPatternBase::loadParams();
    getStaticParam(&mUseSubActorNum_s, "UseSubActorNum");
    getStaticParam(&mRadius_s, "Radius");
    getStaticParam(&mCycleSpeed_s, "CycleSpeed");
}

void SwarmPatternMovingSphere::setSwarmPattern(uking::act::Swarm* swarm, f32 speed) {
    auto& pattern = swarm->getPattern();
    pattern._8 = 2;
    pattern.type = 2;
    pattern.speed = speed;
}

}  // namespace uking::behavior
