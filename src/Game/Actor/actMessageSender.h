#pragma once

#include <basis/seadTypes.h>
#include "Game/Actor/actMessagePayload.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class MessageAck;
class MessageTransceiverBase;
struct MesTransceiverId;
}  // namespace ksys

namespace ksys::act {
class ActorLinkConstDataAccess;
}  // namespace ksys::act

namespace uking::act {

/// Sends one kind of message from an actor and keeps track of whether it was handled.
class MessageSender {
public:
    MessageSender(ksys::act::Actor* actor, const ksys::MessageType& type)
        : mTransceiver(&actor->getMsgTransceiver()), mType(type) {}
    /// The actor has to be set before a message is sent.
    explicit MessageSender(const ksys::MessageType& type) : mTransceiver(nullptr), mType(type) {}
    virtual ~MessageSender() { ; }
    virtual void* getUserData() = 0;

    void setActor(ksys::act::Actor* actor) { mTransceiver = &actor->getMsgTransceiver(); }

    bool sendMessage(const ksys::MesTransceiverId& dest, bool ack);
    bool sendMessageToActor(ksys::act::Actor* actor, bool ack);
    bool sendMessageToProcLink(ksys::act::BaseProcLink* link, bool ack);
    bool sendMessageToAccessor(const ksys::act::ActorLinkConstDataAccess& accessor, bool ack);
    bool sendMessageOnProcessingThread(const ksys::MesTransceiverId& dest, bool ack);
    bool sendMessageToActorOnProcessingThread(ksys::act::Actor* actor, bool ack);
    bool sendMessageToProcLinkOnProcessingThread(ksys::act::BaseProcLink* link, bool ack);
    bool
    sendMessageToAccessorOnProcessingThread(const ksys::act::ActorLinkConstDataAccess& accessor,
                                            bool ack);

    /// @return whether the ack is for a message that was sent by this sender.
    bool handleAck(const ksys::MessageAck& ack);

    bool isSuccess() const { return mIsSuccess; }

protected:
    ksys::MessageTransceiverBase* mTransceiver;
    ksys::MessageType mType;
    bool mIsSuccess = false;
};
KSYS_CHECK_SIZE_NX150(MessageSender, 0x18);

class MessageSenderDisableWeakPoint : public MessageSender {
public:
    explicit MessageSenderDisableWeakPoint(ksys::act::Actor* actor)
        : MessageSender(actor, ksys::MessageType(0x800002f)) {}
    void* getUserData() override { return nullptr; }
};

class MessageSenderEnableWeakPoint : public MessageSender {
public:
    explicit MessageSenderEnableWeakPoint(ksys::act::Actor* actor)
        : MessageSender(actor, ksys::MessageType(0x8000030)) {}
    void* getUserData() override { return nullptr; }
};

class MessageSenderEnemyNotice : public MessageSender {
public:
    explicit MessageSenderEnemyNotice(ksys::act::Actor* actor)
        : MessageSender(actor, ksys::MessageType(0x8000006)) {}
    void* getUserData() override { return &mPayload; }

    void setNoticeData(const ksys::act::BaseProcLink* target, ksys::act::BaseProc* sender, s32 a3,
                       s32 a4, const sead::Vector3f& target_pos, sead::BitFlag8 flags) {
        mPayload.setData(target, sender, a3, a4, target_pos, flags);
    }

    MessagePayload<MessageEnemyNoticeData> mPayload;
};
KSYS_CHECK_SIZE_NX150(MessageSenderEnemyNotice, 0x58);

class MessageSenderCatchWeapon : public MessageSender {
public:
    explicit MessageSenderCatchWeapon(ksys::act::Actor* actor);
    void* getUserData() override { return &mPayload; }

    MessageCatchWeaponPayload mPayload;
};

class MessageSenderPullOut : public MessageSender {
public:
    explicit MessageSenderPullOut(ksys::act::Actor* actor);
    void* getUserData() override { return &mPayload; }

    MessagePullOutPayload mPayload;
};

class MessageSenderBlowOffSpin : public MessageSender {
public:
    explicit MessageSenderBlowOffSpin(ksys::act::Actor* actor)
        : MessageSender(actor, ksys::MessageType(0x8000021)) {}
    void* getUserData() override { return &mPayload; }

    MessagePayload<MessageBlowOffSpinData> mPayload;
};
KSYS_CHECK_SIZE_NX150(MessageSenderBlowOffSpin, 0x30);

class MessageSenderBroadCast : public MessageSender {
public:
    explicit MessageSenderBroadCast(ksys::act::Actor* actor)
        : MessageSender(actor, ksys::MessageType(0x8000040)) {}
    void* getUserData() override { return &mPayload; }

    MessagePayload<ksys::act::BaseProcLink> mPayload;
};

class MessageSenderTargetNotice : public MessageSender {
public:
    explicit MessageSenderTargetNotice(ksys::act::Actor* actor)
        : MessageSender(actor, ksys::MessageType(0x8000007)) {}
    void* getUserData() override { return &mPayload; }

    MessagePayload<ksys::act::BaseProcLink> mPayload;
};

class MessageSenderCallCancelMaybe : public MessageSender {
public:
    explicit MessageSenderCallCancelMaybe(ksys::act::Actor* actor)
        : MessageSender(actor, ksys::MessageType(0x8000008)) {}
    void* getUserData() override { return &mPayload; }

    MessagePayload<ksys::act::BaseProcLink> mPayload;
};

class MessageSenderRepairParts : public MessageSender {
public:
    explicit MessageSenderRepairParts(ksys::act::Actor* actor)
        : MessageSender(actor, ksys::MessageType(0x800001f)) {}
    void* getUserData() override { return &mPayload; }

    MessagePayload<ksys::act::BaseProcLink> mPayload;
};

class MessageSenderDemoCall : public MessageSender {
public:
    explicit MessageSenderDemoCall(ksys::act::Actor* actor)
        : MessageSender(actor, ksys::MessageType(0x8000044)) {}
    void* getUserData() override { return &mPayload; }

    MessagePayload<ksys::act::BaseProcLink> mPayload;
};

class MessageSenderOpenDoor : public MessageSender {
public:
    explicit MessageSenderOpenDoor(ksys::act::Actor* actor)
        : MessageSender(actor, ksys::MessageType(0x8000009)) {}
    void* getUserData() override { return &mPayload; }

    MessagePayload<ksys::act::BaseProcLink> mPayload;
};

class MessageSenderPreyDead : public MessageSender {
public:
    explicit MessageSenderPreyDead(ksys::act::Actor* actor)
        : MessageSender(actor, ksys::MessageType(0x80000a4)) {}
    void* getUserData() override { return &mPayload; }

    MessagePayload<MessagePreyDeadData> mPayload;
};

class MessageSenderAttackerNotice : public MessageSender {
public:
    explicit MessageSenderAttackerNotice(ksys::act::Actor* actor)
        : MessageSender(actor, ksys::MessageType(0x8000017)) {}
    void* getUserData() override { return &mPayload; }

    MessagePayload<MessageAttackerNoticeData> mPayload;
};

class MessageSenderBallOperateMaybe : public MessageSender {
public:
    MessageSenderBallOperateMaybe() : MessageSender(ksys::MessageType(0x8000037)) {}
    void* getUserData() override { return &mPayload; }

    MessagePayload<MessageBallOperateDataMaybe> mPayload;
};
KSYS_CHECK_SIZE_NX150(MessageSenderBallOperateMaybe, 0x70);

class MessageSenderBossBattleRoomRotate : public MessageSender {
public:
    explicit MessageSenderBossBattleRoomRotate(ksys::act::Actor* actor)
        : MessageSender(actor, ksys::MessageType(0x80000d7)) {}
    void* getUserData() override { return &mPayload; }

    MessagePayload<MessageBossBattleRoomRotateData> mPayload;
};

class MessageSenderAttackJustGuarded : public MessageSender {
public:
    explicit MessageSenderAttackJustGuarded(ksys::act::Actor* actor)
        : MessageSender(actor, ksys::MessageType(0x800003e)) {}
    void* getUserData() override { return nullptr; }
};

class MessageSenderAttackGuarded : public MessageSender {
public:
    explicit MessageSenderAttackGuarded(ksys::act::Actor* actor)
        : MessageSender(actor, ksys::MessageType(0x800003f)) {}
    void* getUserData() override { return nullptr; }
};

class MessageSenderAttackHadNoEffect : public MessageSender {
public:
    explicit MessageSenderAttackHadNoEffect(ksys::act::Actor* actor)
        : MessageSender(actor, ksys::MessageType(0x800006e)), mPayload(actor) {}
    void* getUserData() override { return &mPayload; }

    void setSender(ksys::act::BaseProc* sender) { mPayload.acquire(sender); }

    MessageLinkPayload mPayload;
};

class MessageSenderWeaponHitNoDamage : public MessageSender {
public:
    explicit MessageSenderWeaponHitNoDamage(ksys::act::Actor* actor)
        : MessageSender(actor, ksys::MessageType(0x80000b5)) {}
    void* getUserData() override { return nullptr; }
};

}  // namespace uking::act
