#include "Game/Actor/Behavior/behaviorAwarenessScale.h"

namespace uking::behavior {

AwarenessScale::AwarenessScale(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

AwarenessScale::~AwarenessScale() = default;

bool AwarenessScale::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void AwarenessScale::enter() {}

void AwarenessScale::calc() {}

// FIXME: implement
void AwarenessScale::leave() {}

void AwarenessScale::loadParams() {
    getStaticParam(&mSight_s, "Sight");
    getStaticParam(&mHearing_s, "Hearing");
    getStaticParam(&mTerror_s, "Terror");
    getStaticParam(&mWorry_s, "Worry");
}

}  // namespace uking::behavior
