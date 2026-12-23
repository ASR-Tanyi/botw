#pragma once

#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class DisableWeakPointActor : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(DisableWeakPointActor, ksys::act::ai::Behavior)
public:
    explicit DisableWeakPointActor(const InitArg& arg);
    ~DisableWeakPointActor() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    sead::SafeString mWeakPointKey_s{};
    uking::act::MessageSenderDisableWeakPoint mDisableMessageSender{mActor};
    uking::act::MessageSenderEnableWeakPoint mEnableMessageSender{mActor};
};
KSYS_CHECK_SIZE_NX150(DisableWeakPointActor, 0x68);

}  // namespace uking::behavior
