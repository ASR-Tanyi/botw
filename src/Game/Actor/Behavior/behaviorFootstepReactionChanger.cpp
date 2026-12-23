#include "Game/Actor/Behavior/behaviorFootstepReactionChanger.h"

namespace uking::behavior {

FootstepReactionChanger::FootstepReactionChanger(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

FootstepReactionChanger::~FootstepReactionChanger() = default;

bool FootstepReactionChanger::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void FootstepReactionChanger::enter() {}

void FootstepReactionChanger::calc() {}

// FIXME: implement
void FootstepReactionChanger::leave() {}

void FootstepReactionChanger::loadParams() {
    getStaticParam(&mChangeDuration_s, "ChangeDuration");
    getStaticParam(&mReactionType_s, "ReactionType");
    getStaticParam(&mScaleType_s, "ScaleType");
}

}  // namespace uking::behavior
