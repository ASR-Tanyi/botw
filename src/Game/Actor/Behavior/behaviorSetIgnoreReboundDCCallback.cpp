#include "Game/Actor/Behavior/behaviorSetIgnoreReboundDCCallback.h"
#include "Game/Actor/AI/aiActorUtil.h"

namespace uking::behavior {

SetIgnoreReboundDCCallback::SetIgnoreReboundDCCallback(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

SetIgnoreReboundDCCallback::~SetIgnoreReboundDCCallback() = default;

bool SetIgnoreReboundDCCallback::init_(sead::Heap* heap) {
    return true;
}

void SetIgnoreReboundDCCallback::enter() {
    uking::ai::addDamageCallback(mActor, 1, &mDamageCallback);

    using EnableFlag = uking::act::IgnoreReboundDamageCallback::EnableFlag;
    mDamageCallback.mEnableFlags.change(EnableFlag::Rebound, *mEnableRebound_s);
    mDamageCallback.mEnableFlags.change(EnableFlag::ReboundStrong, *mEnableReboundStrong_s);
    mDamageCallback.mEnableFlags.change(EnableFlag::ReboundSuper, *mEnableReboundSuper_s);
}

void SetIgnoreReboundDCCallback::calc() {}

void SetIgnoreReboundDCCallback::leave() {
    uking::ai::removeDamageCallback(mActor, &mDamageCallback);
}

void SetIgnoreReboundDCCallback::loadParams() {
    getStaticParam(&mEnableRebound_s, "EnableRebound");
    getStaticParam(&mEnableReboundStrong_s, "EnableReboundStrong");
    getStaticParam(&mEnableReboundSuper_s, "EnableReboundSuper");
}

}  // namespace uking::behavior
