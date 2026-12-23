#include "Game/Actor/Behavior/behaviorSetAttension.h"

namespace uking::behavior {

SetAttension::SetAttension(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

SetAttension::~SetAttension() = default;

bool SetAttension::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void SetAttension::enter() {}

void SetAttension::calc() {}

// FIXME: implement
void SetAttension::leave() {}

void SetAttension::loadParams() {
    getStaticParam(&mSetState_s, "SetState");
    getStaticParam(&mAttKey_s, "AttKey");
}

}  // namespace uking::behavior
