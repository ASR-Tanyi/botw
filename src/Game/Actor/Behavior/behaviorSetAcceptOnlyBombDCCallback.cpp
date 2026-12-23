#include "Game/Actor/Behavior/behaviorSetAcceptOnlyBombDCCallback.h"

namespace uking::behavior {

SetAcceptOnlyBombDCCallback::SetAcceptOnlyBombDCCallback(const InitArg& arg)
    : SetDamageCallback(arg) {}

SetAcceptOnlyBombDCCallback::~SetAcceptOnlyBombDCCallback() = default;

bool SetAcceptOnlyBombDCCallback::init_(sead::Heap* heap) {
    return SetDamageCallback::init_(heap);
}

void SetAcceptOnlyBombDCCallback::enter() {
    SetDamageCallback::enter();
    mDamageCallback.mIsThroughEffectiveDamage = *mIsThroughEffectiveDamage_s;
    mDamageCallback.mIsThroughDieAttribute = *mIsThroughDieAttribute_s;
}

void SetAcceptOnlyBombDCCallback::calc() {
    SetDamageCallback::calc();
}

void SetAcceptOnlyBombDCCallback::leave() {
    SetDamageCallback::leave();
}

void SetAcceptOnlyBombDCCallback::loadParams() {
    SetDamageCallback::loadParams();
    getStaticParam(&mIsThroughEffectiveDamage_s, "IsThroughEffectiveDamage");
    getStaticParam(&mIsThroughDieAttribute_s, "IsThroughDieAttribute");
}

}  // namespace uking::behavior
