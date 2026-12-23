#include "Game/Actor/Behavior/behaviorAwarenessScaleByASEvent.h"

namespace uking::behavior {

AwarenessScaleByASEvent::AwarenessScaleByASEvent(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

AwarenessScaleByASEvent::~AwarenessScaleByASEvent() = default;

bool AwarenessScaleByASEvent::init_(sead::Heap* heap) {
    return true;
}

void AwarenessScaleByASEvent::enter() {}

// FIXME: implement
void AwarenessScaleByASEvent::calc() {}

// FIXME: implement
void AwarenessScaleByASEvent::leave() {}

void AwarenessScaleByASEvent::loadParams() {}

}  // namespace uking::behavior
