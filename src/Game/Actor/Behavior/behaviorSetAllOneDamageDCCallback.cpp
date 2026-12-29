#include "Game/Actor/Behavior/behaviorSetAllOneDamageDCCallback.h"

namespace uking::behavior {

SetAllOneDamageDCCallback::SetAllOneDamageDCCallback(const InitArg& arg) : SetDamageCallback(arg) {}

SetAllOneDamageDCCallback::~SetAllOneDamageDCCallback() = default;

bool SetAllOneDamageDCCallback::init_(sead::Heap* heap) {
    return SetDamageCallback::init_(heap);
}

void SetAllOneDamageDCCallback::enter() {
    SetDamageCallback::enter();
}

void SetAllOneDamageDCCallback::calc() {
    SetDamageCallback::calc();
}

void SetAllOneDamageDCCallback::leave() {
    SetDamageCallback::leave();
}

void SetAllOneDamageDCCallback::loadParams() {
    SetDamageCallback::loadParams();
}

void SetAllOneDamageDCCallback::DamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
                                                     ksys::act::DamageCallbackDataBase* data) {
    if (s32(*a1) > 1)
        *a1 = 1;
}

}  // namespace uking::behavior
