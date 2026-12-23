#include "Game/Actor/Behavior/behaviorSetNoReactionDCCallBack.h"

namespace uking::behavior {

SetNoReactionDCCallBack::SetNoReactionDCCallBack(const InitArg& arg) : SetDamageCallback(arg) {}

SetNoReactionDCCallBack::~SetNoReactionDCCallBack() = default;

bool SetNoReactionDCCallBack::init_(sead::Heap* heap) {
    return SetDamageCallback::init_(heap);
}

void SetNoReactionDCCallBack::enter() {
    SetDamageCallback::enter();
}

void SetNoReactionDCCallBack::calc() {
    SetDamageCallback::calc();
}

void SetNoReactionDCCallBack::leave() {
    SetDamageCallback::leave();
}

void SetNoReactionDCCallBack::loadParams() {
    SetDamageCallback::loadParams();
}

}  // namespace uking::behavior
