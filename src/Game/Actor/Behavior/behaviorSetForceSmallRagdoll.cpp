#include "Game/Actor/Behavior/behaviorSetForceSmallRagdoll.h"

namespace uking::behavior {

SetForceSmallRagdoll::SetForceSmallRagdoll(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

SetForceSmallRagdoll::~SetForceSmallRagdoll() = default;

bool SetForceSmallRagdoll::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void SetForceSmallRagdoll::enter() {}

void SetForceSmallRagdoll::calc() {}

// FIXME: implement
void SetForceSmallRagdoll::leave() {}

void SetForceSmallRagdoll::loadParams() {}

}  // namespace uking::behavior
