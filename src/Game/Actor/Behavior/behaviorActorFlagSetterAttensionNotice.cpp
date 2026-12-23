#include "Game/Actor/Behavior/behaviorActorFlagSetterAttensionNotice.h"

namespace uking::behavior {

ActorFlagSetterAttensionNotice::ActorFlagSetterAttensionNotice(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

ActorFlagSetterAttensionNotice::~ActorFlagSetterAttensionNotice() = default;

bool ActorFlagSetterAttensionNotice::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void ActorFlagSetterAttensionNotice::enter() {}

void ActorFlagSetterAttensionNotice::calc() {}

void ActorFlagSetterAttensionNotice::leave() {}

void ActorFlagSetterAttensionNotice::loadParams() {
    getStaticParam(&mMode_s, "Mode");
    getStaticParam(&mSetValue_s, "SetValue");
}

}  // namespace uking::behavior
