#include "Game/Actor/Behavior/behaviorSpeedEmitInterest.h"

namespace uking::behavior {

SpeedEmitInterest::SpeedEmitInterest(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

SpeedEmitInterest::~SpeedEmitInterest() = default;

bool SpeedEmitInterest::init_(sead::Heap* heap) {
    return true;
}

void SpeedEmitInterest::enter() {}

// FIXME: implement
void SpeedEmitInterest::calc() {}

void SpeedEmitInterest::leave() {}

void SpeedEmitInterest::loadParams() {
    getStaticParam(&mLevel_s, "Level");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mIsTargetNPC_s, "IsTargetNPC");
}

}  // namespace uking::behavior
