#include "Game/Actor/Behavior/behaviorOffSmallRagdollReaction.h"

namespace uking::behavior {

OffSmallRagdollReaction::OffSmallRagdollReaction(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

OffSmallRagdollReaction::~OffSmallRagdollReaction() = default;

bool OffSmallRagdollReaction::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void OffSmallRagdollReaction::enter() {}

void OffSmallRagdollReaction::calc() {}

// FIXME: implement
void OffSmallRagdollReaction::leave() {}

void OffSmallRagdollReaction::loadParams() {}

}  // namespace uking::behavior
