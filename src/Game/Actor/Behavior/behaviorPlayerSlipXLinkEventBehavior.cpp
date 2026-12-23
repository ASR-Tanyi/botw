#include "Game/Actor/Behavior/behaviorPlayerSlipXLinkEventBehavior.h"

namespace uking::behavior {

PlayerSlipXLinkEventBehavior::PlayerSlipXLinkEventBehavior(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

PlayerSlipXLinkEventBehavior::~PlayerSlipXLinkEventBehavior() = default;

bool PlayerSlipXLinkEventBehavior::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void PlayerSlipXLinkEventBehavior::enter() {}

// FIXME: implement
void PlayerSlipXLinkEventBehavior::calc() {}

// FIXME: implement
void PlayerSlipXLinkEventBehavior::leave() {}

void PlayerSlipXLinkEventBehavior::loadParams() {}

}  // namespace uking::behavior
