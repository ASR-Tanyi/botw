#include "Game/Actor/Behavior/behaviorDisableWeakPointActor.h"

namespace uking::behavior {

DisableWeakPointActor::DisableWeakPointActor(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

DisableWeakPointActor::~DisableWeakPointActor() = default;

bool DisableWeakPointActor::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void DisableWeakPointActor::enter() {}

void DisableWeakPointActor::calc() {}

// FIXME: implement
void DisableWeakPointActor::leave() {}

void DisableWeakPointActor::loadParams() {
    getStaticParam(&mWeakPointKey_s, "WeakPointKey");
}

}  // namespace uking::behavior
