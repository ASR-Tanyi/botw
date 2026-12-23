#pragma once

#include "Game/Actor/Behavior/behaviorCancelMessageSendToPartsBase.h"

namespace uking::behavior {

class CancelMessageSendToParts : public CancelMessageSendToPartsBase {
    SEAD_RTTI_OVERRIDE(CancelMessageSendToParts, CancelMessageSendToPartsBase)
public:
    explicit CancelMessageSendToParts(const InitArg& arg);
    ~CancelMessageSendToParts() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;
    void prepareMessage() override;
    uking::act::MessageSender* getMessageSender() override;

protected:
    uking::act::MessageSenderCallCancelMaybe mMessageSender{mActor};
};
KSYS_CHECK_SIZE_NX150(CancelMessageSendToParts, 0x80);

}  // namespace uking::behavior
