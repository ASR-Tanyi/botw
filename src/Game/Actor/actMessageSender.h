#pragma once

#include <basis/seadTypes.h>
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
    virtual ~MessageSender() { ; }
    virtual void* getUserData() = 0;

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
    struct Notice {
        ksys::act::BaseProcLink target;
        ksys::act::BaseProcLink sender;
        s32 _20 = 0x7fffffff;
        s32 _24 = 0;
        sead::Vector3f target_pos = sead::Vector3f::zero;
        bool _34 = false;
    };

    explicit MessageSenderEnemyNotice(ksys::act::Actor* actor)
        : MessageSender(actor, ksys::MessageType(0x8000006)) {}
    void* getUserData() override { return &mNotice; }

    Notice mNotice;
};
KSYS_CHECK_SIZE_NX150(MessageSenderEnemyNotice, 0x50);

}  // namespace uking::act
