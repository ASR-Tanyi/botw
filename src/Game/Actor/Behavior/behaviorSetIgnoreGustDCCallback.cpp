#include "Game/Actor/Behavior/behaviorSetIgnoreGustDCCallback.h"

namespace uking::behavior {

SetIgnoreGustDCCallback::SetIgnoreGustDCCallback(const InitArg& arg) : SetDamageCallback(arg) {}

SetIgnoreGustDCCallback::~SetIgnoreGustDCCallback() = default;

bool SetIgnoreGustDCCallback::init_(sead::Heap* heap) {
    return SetDamageCallback::init_(heap);
}

void SetIgnoreGustDCCallback::enter() {
    SetDamageCallback::enter();
}

void SetIgnoreGustDCCallback::calc() {
    SetDamageCallback::calc();
}

void SetIgnoreGustDCCallback::leave() {
    SetDamageCallback::leave();
}

void SetIgnoreGustDCCallback::loadParams() {
    SetDamageCallback::loadParams();
}

}  // namespace uking::behavior
