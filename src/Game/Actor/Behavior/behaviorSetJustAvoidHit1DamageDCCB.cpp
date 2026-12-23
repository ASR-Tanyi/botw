#include "Game/Actor/Behavior/behaviorSetJustAvoidHit1DamageDCCB.h"

namespace uking::behavior {

SetJustAvoidHit1DamageDCCB::SetJustAvoidHit1DamageDCCB(const InitArg& arg)
    : SetDamageCallback(arg) {}

SetJustAvoidHit1DamageDCCB::~SetJustAvoidHit1DamageDCCB() = default;

bool SetJustAvoidHit1DamageDCCB::init_(sead::Heap* heap) {
    return SetDamageCallback::init_(heap);
}

void SetJustAvoidHit1DamageDCCB::enter() {
    SetDamageCallback::enter();
}

void SetJustAvoidHit1DamageDCCB::calc() {
    SetDamageCallback::calc();
}

void SetJustAvoidHit1DamageDCCB::leave() {
    SetDamageCallback::leave();
}

void SetJustAvoidHit1DamageDCCB::loadParams() {
    SetDamageCallback::loadParams();
}

// FIXME: implement
void SetJustAvoidHit1DamageDCCB::DamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
                                                      u64 a6) {}

}  // namespace uking::behavior
