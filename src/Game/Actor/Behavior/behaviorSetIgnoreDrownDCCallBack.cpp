#include "Game/Actor/Behavior/behaviorSetIgnoreDrownDCCallBack.h"

namespace uking::behavior {

SetIgnoreDrownDCCallBack::SetIgnoreDrownDCCallBack(const InitArg& arg) : SetDamageCallback(arg) {}

SetIgnoreDrownDCCallBack::~SetIgnoreDrownDCCallBack() = default;

bool SetIgnoreDrownDCCallBack::init_(sead::Heap* heap) {
    return SetDamageCallback::init_(heap);
}

void SetIgnoreDrownDCCallBack::enter() {
    SetDamageCallback::enter();
}

void SetIgnoreDrownDCCallBack::calc() {
    SetDamageCallback::calc();
}

void SetIgnoreDrownDCCallBack::leave() {
    SetDamageCallback::leave();
}

void SetIgnoreDrownDCCallBack::loadParams() {
    SetDamageCallback::loadParams();
}

}  // namespace uking::behavior
