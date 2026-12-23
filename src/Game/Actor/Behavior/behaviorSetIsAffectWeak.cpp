#include "Game/Actor/Behavior/behaviorSetIsAffectWeak.h"

namespace uking::behavior {

SetIsAffectWeak::SetIsAffectWeak(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

SetIsAffectWeak::~SetIsAffectWeak() = default;

bool SetIsAffectWeak::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void SetIsAffectWeak::enter() {}

void SetIsAffectWeak::calc() {}

// FIXME: implement
void SetIsAffectWeak::leave() {}

void SetIsAffectWeak::loadParams() {
    getStaticParam(&mIsAffect_s, "IsAffect");
}

}  // namespace uking::behavior
