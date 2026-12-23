#pragma once

#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class MessageSenderMagneFollowRatio : public uking::act::MessageSender {
public:
    explicit MessageSenderMagneFollowRatio(ksys::act::Actor* actor)
        : MessageSender(actor, ksys::MessageType(0x80000b1)) {}
    void* getUserData() override { return &mRatio; }

    f32 mRatio = 1.0f;
};

class PartsMagneFollowRatioChanger : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(PartsMagneFollowRatioChanger, ksys::act::ai::Behavior)
public:
    explicit PartsMagneFollowRatioChanger(const InitArg& arg);
    ~PartsMagneFollowRatioChanger() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    const f32* mRatio_s{};
    sead::SafeString mPartsName_s{};
    MessageSenderMagneFollowRatio mMessageSender{mActor};
};
KSYS_CHECK_SIZE_NX150(PartsMagneFollowRatioChanger, 0x60);

}  // namespace uking::behavior
