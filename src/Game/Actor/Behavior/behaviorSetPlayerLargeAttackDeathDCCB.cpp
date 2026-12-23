#include "Game/Actor/Behavior/behaviorSetPlayerLargeAttackDeathDCCB.h"

namespace uking::behavior {

SetPlayerLargeAttackDeathDCCB::SetPlayerLargeAttackDeathDCCB(const InitArg& arg)
    : SetDamageCallback(arg) {}

SetPlayerLargeAttackDeathDCCB::~SetPlayerLargeAttackDeathDCCB() = default;

bool SetPlayerLargeAttackDeathDCCB::init_(sead::Heap* heap) {
    return SetDamageCallback::init_(heap);
}

void SetPlayerLargeAttackDeathDCCB::enter() {
    SetDamageCallback::enter();
}

void SetPlayerLargeAttackDeathDCCB::calc() {
    SetDamageCallback::calc();
}

void SetPlayerLargeAttackDeathDCCB::leave() {
    SetDamageCallback::leave();
}

void SetPlayerLargeAttackDeathDCCB::loadParams() {
    SetDamageCallback::loadParams();
}

// FIXME: implement
void SetPlayerLargeAttackDeathDCCB::DamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4,
                                                         u32* a5, u64 a6) {}

}  // namespace uking::behavior
