#include "Game/Actor/Behavior/behaviorInvincible.h"

namespace uking::behavior {

Invincible::Invincible(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

Invincible::~Invincible() = default;

bool Invincible::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void Invincible::enter() {}

void Invincible::calc() {}

// FIXME: implement
void Invincible::leave() {}

void Invincible::loadParams() {}

}  // namespace uking::behavior
