#pragma once

#include "Game/Actor/AI/aiMessageReceiveCheckBasic.h"
#include "Game/Actor/actMessageReceiver.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class MessageReceiveCheck : public MessageReceiveCheckBasic {
    SEAD_RTTI_OVERRIDE(MessageReceiveCheck, MessageReceiveCheckBasic)
public:
    explicit MessageReceiveCheck(const InitArg& arg);
    ~MessageReceiveCheck() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message* message) override;

protected:
    // static_param at offset 0x40
    const int* mMsgType_s{};
    act::MessageReceiver8000045 _48;
    act::MessageSenderBroadCast _80{mActor};
};

}  // namespace uking::ai
