#include "Game/Actor/Behavior/behaviorSetGuardJustDamageCallback.h"

namespace uking::behavior {

SetGuardJustDamageCallback::SetGuardJustDamageCallback(const InitArg& arg)
    : SetDamageCallback(arg) {}

SetGuardJustDamageCallback::~SetGuardJustDamageCallback() = default;

bool SetGuardJustDamageCallback::init_(sead::Heap* heap) {
    if (!SetDamageCallback::init_(heap))
        return false;

    mDamageCallback.mDamage = *mDamage_s;
    return true;
}

void SetGuardJustDamageCallback::loadParams() {
    SetDamageCallback::loadParams();
    getStaticParam(&mDamage_s, "Damage");
}

}  // namespace uking::behavior
