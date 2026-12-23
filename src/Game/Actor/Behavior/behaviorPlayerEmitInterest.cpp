#include "Game/Actor/Behavior/behaviorPlayerEmitInterest.h"

namespace uking::behavior {

PlayerEmitInterest::PlayerEmitInterest(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

PlayerEmitInterest::~PlayerEmitInterest() = default;

bool PlayerEmitInterest::init_(sead::Heap* heap) {
    return true;
}

void PlayerEmitInterest::enter() {}

// FIXME: implement
void PlayerEmitInterest::calc() {}

void PlayerEmitInterest::leave() {}

void PlayerEmitInterest::loadParams() {
    getStaticParam(&mLevelBase_s, "LevelBase");
    getStaticParam(&mLevelNaked_s, "LevelNaked");
    getStaticParam(&mIsTargetNPC_s, "IsTargetNPC");
}

}  // namespace uking::behavior
