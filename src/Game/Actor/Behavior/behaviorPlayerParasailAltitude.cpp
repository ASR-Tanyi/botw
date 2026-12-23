#include "Game/Actor/Behavior/behaviorPlayerParasailAltitude.h"

namespace uking::behavior {

PlayerParasailAltitude::PlayerParasailAltitude(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

PlayerParasailAltitude::~PlayerParasailAltitude() = default;

bool PlayerParasailAltitude::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void PlayerParasailAltitude::enter() {}

// FIXME: implement
void PlayerParasailAltitude::calc() {}

// FIXME: implement
void PlayerParasailAltitude::leave() {}

void PlayerParasailAltitude::loadParams() {}

}  // namespace uking::behavior
