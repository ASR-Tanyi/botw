#include "Game/Actor/Behavior/behaviorCancelMessageSendToParts.h"

namespace uking::behavior {

CancelMessageSendToParts::CancelMessageSendToParts(const InitArg& arg)
    : CancelMessageSendToPartsBase(arg) {}

CancelMessageSendToParts::~CancelMessageSendToParts() = default;

bool CancelMessageSendToParts::init_(sead::Heap* heap) {
    return CancelMessageSendToPartsBase::init_(heap);
}

void CancelMessageSendToParts::enter() {
    CancelMessageSendToPartsBase::enter();
}

void CancelMessageSendToParts::calc() {
    CancelMessageSendToPartsBase::calc();
}

void CancelMessageSendToParts::leave() {
    CancelMessageSendToPartsBase::leave();
}

void CancelMessageSendToParts::loadParams() {
    CancelMessageSendToPartsBase::loadParams();
}

// FIXME: implement
void CancelMessageSendToParts::prepareMessage() {}

uking::act::MessageSender* CancelMessageSendToParts::getMessageSender() {
    return &mMessageSender;
}

}  // namespace uking::behavior
