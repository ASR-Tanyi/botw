#include "Game/Actor/Behavior/behaviorSetDamageCallback.h"
#include "Game/Actor/AI/aiActorUtil.h"

namespace uking::behavior {

SetDamageCallback::SetDamageCallback(const InitArg& arg) : ksys::act::ai::Behavior(arg) {}

SetDamageCallback::~SetDamageCallback() = default;

bool SetDamageCallback::init_(sead::Heap* heap) {
    return true;
}

void SetDamageCallback::enter() {
    uking::ai::addDamageCallback(mActor, *mTiming_s, getDamageCallback());
}

void SetDamageCallback::calc() {}

void SetDamageCallback::leave() {
    uking::ai::removeDamageCallback(mActor, getDamageCallback());
}

void SetDamageCallback::loadParams() {
    getStaticParam(&mTiming_s, "Timing");
}

}  // namespace uking::behavior
