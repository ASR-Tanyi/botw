#include "Game/Actor/Behavior/behaviorFootstepSilencer.h"

namespace uking::behavior {

FootstepSilencer::FootstepSilencer(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

FootstepSilencer::~FootstepSilencer() = default;

bool FootstepSilencer::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void FootstepSilencer::enter() {}

void FootstepSilencer::calc() {}

// FIXME: implement
void FootstepSilencer::leave() {}

void FootstepSilencer::loadParams() {}

}  // namespace uking::behavior
