#include "Game/Actor/Behavior/behaviorCanRideAnimalTerror.h"

namespace uking::behavior {

CanRideAnimalTerror::CanRideAnimalTerror(const InitArg& arg) : TerrorBehavior(arg) {}

CanRideAnimalTerror::~CanRideAnimalTerror() = default;

bool CanRideAnimalTerror::init_(sead::Heap* heap) {
    return TerrorBehavior::init_(heap);
}

void CanRideAnimalTerror::enter() {
    TerrorBehavior::enter();
    mRiddenTimer.reset(-1.0f);
}

void CanRideAnimalTerror::calc() {
    TerrorBehavior::calc();
    updateTerrorLevelByTimer();
}

// FIXME: implement
void CanRideAnimalTerror::updateTerrorLevelByTimer() {}

void CanRideAnimalTerror::leave() {
    TerrorBehavior::leave();
}

void CanRideAnimalTerror::loadParams() {
    TerrorBehavior::loadParams();
    getStaticParam(&mLevelForRiddenPlayer_s, "LevelForRiddenPlayer");
}

}  // namespace uking::behavior
