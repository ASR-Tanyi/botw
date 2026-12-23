#include "Game/Actor/Behavior/behaviorRagdollSmallDamageIdxChanger.h"

namespace uking::behavior {

RagdollSmallDamageIdxChanger::RagdollSmallDamageIdxChanger(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

RagdollSmallDamageIdxChanger::~RagdollSmallDamageIdxChanger() = default;

bool RagdollSmallDamageIdxChanger::init_(sead::Heap* heap) {
    return true;
}

// FIXME: implement
void RagdollSmallDamageIdxChanger::enter() {}

// FIXME: implement
void RagdollSmallDamageIdxChanger::calc() {}

// FIXME: implement
void RagdollSmallDamageIdxChanger::leave() {}

void RagdollSmallDamageIdxChanger::loadParams() {
    getStaticParam(&mIsChinkCheck_s, "IsChinkCheck");
    getStaticParam(&mKeyName_s, "KeyName");
}

}  // namespace uking::behavior
