#include "Game/Actor/Behavior/behaviorCancelMessageSendToPartsBase.h"

namespace uking::behavior {

CancelMessageSendToPartsBase::CancelMessageSendToPartsBase(const InitArg& arg)
    : ksys::act::ai::Behavior(arg) {}

CancelMessageSendToPartsBase::~CancelMessageSendToPartsBase() = default;

bool CancelMessageSendToPartsBase::init_(sead::Heap* heap) {
    return true;
}

void CancelMessageSendToPartsBase::enter() {
    if (*mIsEnter_s) {
        prepareMessage();
        sendMessageToPartsActor();
    }
}

// FIXME: implement
void CancelMessageSendToPartsBase::sendMessageToPartsActor() {}

void CancelMessageSendToPartsBase::calc() {}

void CancelMessageSendToPartsBase::leave() {
    if (*mIsLeave_s) {
        prepareMessage();
        sendMessageToPartsActor();
    }
}

void CancelMessageSendToPartsBase::loadParams() {
    getStaticParam(&mIsEnter_s, "IsEnter");
    getStaticParam(&mIsLeave_s, "IsLeave");
    getStaticParam(&mIsChangeChild_s, "IsChangeChild");
    getStaticParam(&mPartsName_s, "PartsName");
}

void CancelMessageSendToPartsBase::onChangeChild() {
    if (*mIsChangeChild_s) {
        prepareMessage();
        sendMessageToPartsActor();
    }
}

}  // namespace uking::behavior
