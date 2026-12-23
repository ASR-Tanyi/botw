#include "Game/Actor/Behavior/behaviorLookAtOwnedHorse.h"

namespace uking::behavior {

LookAtOwnedHorse::LookAtOwnedHorse(const InitArg& arg) : InterestNeckControl(arg) {}

LookAtOwnedHorse::~LookAtOwnedHorse() = default;

// FIXME: implement
bool LookAtOwnedHorse::init_(sead::Heap* heap) {
    return true;
}

void LookAtOwnedHorse::enter() {
    InterestNeckControl::enter();
}

// FIXME: implement
void LookAtOwnedHorse::calc() {}

void LookAtOwnedHorse::leave() {
    InterestNeckControl::leave();
}

void LookAtOwnedHorse::loadParams() {
    InterestNeckControl::loadParams();
    getStaticParam(&mDistance_s, "Distance");
}

}  // namespace uking::behavior
