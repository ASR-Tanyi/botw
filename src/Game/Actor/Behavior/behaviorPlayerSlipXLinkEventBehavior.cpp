#include "Game/Actor/Behavior/behaviorPlayerSlipXLinkEventBehavior.h"

namespace uking::behavior {

PlayerSlipXLinkEventBehavior::PlayerSlipXLinkEventBehavior(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

PlayerSlipXLinkEventBehavior::~PlayerSlipXLinkEventBehavior() = default;

bool PlayerSlipXLinkEventBehavior::init_(sead::Heap* heap) {
    return true;
}

void PlayerSlipXLinkEventBehavior::enter() {
    _48 = 0.0f;
    _4c = 0;
    _51 = false;
}

// FIXME: implement
void PlayerSlipXLinkEventBehavior::calc() {}

// FIXME: implement
void PlayerSlipXLinkEventBehavior::leave() {}

void PlayerSlipXLinkEventBehavior::loadParams() {}

}  // namespace uking::behavior
