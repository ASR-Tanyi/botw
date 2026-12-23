#pragma once

#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class CancelMessageSendToPartsBase : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(CancelMessageSendToPartsBase, ksys::act::ai::Behavior)
public:
    explicit CancelMessageSendToPartsBase(const InitArg& arg);
    ~CancelMessageSendToPartsBase() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void sendMessageToPartsActor();
    void calc() override;
    void leave() override;
    void loadParams() override;
    void onChangeChild() override;
    virtual void prepareMessage() {}
    virtual uking::act::MessageSender* getMessageSender() { return nullptr; }

protected:
    const bool* mIsEnter_s{};
    const bool* mIsLeave_s{};
    const bool* mIsChangeChild_s{};
    sead::SafeString mPartsName_s{};
};

}  // namespace uking::behavior
