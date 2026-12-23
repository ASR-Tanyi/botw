#pragma once

#include "Game/Actor/actMessagePayload.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/Utils/Thread/MessageTransceiverId.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Receives one kind of message and remembers whether it was received, together with its data.
class MessageReceiver {
public:
    virtual ~MessageReceiver() = default;
    /// @return whether the message was handled by this receiver.
    virtual bool receive(const ksys::Message& message) = 0;
    virtual void resetPayload() {}

    bool isReceived() const { return mIsReceived; }
    ksys::act::BaseProcLink& getSender() { return mSender; }
    const ksys::MesTransceiverId& getSource() const { return mSource; }

    void reset() {
        mIsReceived = false;
        mSender.reset();
        resetPayload();
    }

protected:
    void setReceived(const ksys::Message& message) {
        mIsReceived = true;
        mSource = message.getSource();
    }

    bool receiveImpl(const ksys::Message& message, u32 type) {
        if (message.getType() != ksys::MessageType(type))
            return false;

        setReceived(message);
        return true;
    }

    template <typename T>
    bool receiveImpl(const ksys::Message& message, u32 type, MessagePayload<T>* payload) {
        if (message.getType() != ksys::MessageType(type))
            return false;

        auto* data = static_cast<MessagePayload<T>*>(message.getUserData());
        if (!data)
            return false;

        data->get(&payload->getData());
        setReceived(message);
        return true;
    }

    ksys::act::BaseProcLink mSender;
    ksys::MesTransceiverId mSource;
    bool mIsReceived = false;
};
KSYS_CHECK_SIZE_NX150(MessageReceiver, 0x38);

}  // namespace uking::act
