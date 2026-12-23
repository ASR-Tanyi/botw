#include "Game/Actor/Behavior/behaviorSetNoWeakHitReactionDCCallBack.h"

namespace uking::behavior {

SetNoWeakHitReactionDCCallBack::SetNoWeakHitReactionDCCallBack(const InitArg& arg)
    : SetDamageCallback(arg) {}

SetNoWeakHitReactionDCCallBack::~SetNoWeakHitReactionDCCallBack() = default;

bool SetNoWeakHitReactionDCCallBack::init_(sead::Heap* heap) {
    return SetDamageCallback::init_(heap);
}

void SetNoWeakHitReactionDCCallBack::enter() {
    SetDamageCallback::enter();
}

void SetNoWeakHitReactionDCCallBack::calc() {
    SetDamageCallback::calc();
}

void SetNoWeakHitReactionDCCallBack::leave() {
    SetDamageCallback::leave();
}

void SetNoWeakHitReactionDCCallBack::loadParams() {
    SetDamageCallback::loadParams();
}

}  // namespace uking::behavior
