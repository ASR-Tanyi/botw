#include "Game/Actor/Behavior/behaviorSetAttensionASEvent.h"

namespace uking::behavior {

SetAttensionASEvent::SetAttensionASEvent(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

SetAttensionASEvent::~SetAttensionASEvent() = default;

bool SetAttensionASEvent::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void SetAttensionASEvent::enter() {}

// FIXME: implement
void SetAttensionASEvent::calc() {}

// FIXME: implement
void SetAttensionASEvent::leave() {}

void SetAttensionASEvent::loadParams() {
    getStaticParam(&mAttKey_s, "AttKey");
}

}  // namespace uking::behavior
