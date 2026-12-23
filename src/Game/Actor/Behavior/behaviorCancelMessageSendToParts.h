#pragma once

#include <thread/seadAtomic.h>
#include "Game/Actor/Behavior/behaviorCancelMessageSendToPartsBase.h"

namespace uking::behavior {

class MessageSenderCancel : public uking::act::MessageSender {
public:
    explicit MessageSenderCancel(ksys::act::Actor* actor)
        : MessageSender(actor, ksys::MessageType(0x8000008)) {}
    void* getUserData() override { return &mLink; }

    ksys::act::BaseProcLink mLink;
};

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
    MessageSenderCancel mMessageSender{mActor};
    sead::Atomic<s32> mLock = 0;
};
KSYS_CHECK_SIZE_NX150(CancelMessageSendToParts, 0x80);

}  // namespace uking::behavior
