#pragma once

#include "Game/Actor/actMessageReceiverBase.h"
#include "KingSystem/ActorSystem/Attention/actAttention.h"

namespace ksys::act {
class Actor;
}

namespace uking::act {
class RearmingAttentionBinder;
}

namespace uking::ai {
bool handleGetItemMessage(const ksys::Message* message, act::RearmingAttentionBinder* binder,
                          ksys::act::Actor* actor, ksys::act::Actor* item);
}

namespace uking::act {

/// Receives the messages that are sent when the player selects an action of an attention client.
class AttentionBinder : public MessageReceiver {
public:
    explicit AttentionBinder(u32 action_code) : mActionCode(action_code) {}

    bool receive(const ksys::Message& message) override;
    void resetPayload() override { _38 = false; }

    /// Handles any message that is sent by the attention system.
    bool receiveAnyPlayerAttentionMessageMaybe(const ksys::Message& message);

protected:
    u32 mActionCode;
    u8 _38 = false;
};

/// An attention binder for a fixed action.
template <ksys::act::AttActionCode Code>
class ActionAttentionBinder : public AttentionBinder {
public:
    ActionAttentionBinder() : AttentionBinder(u32(Code)) {}
};

/// Used by things that give an item to the player.
class RearmingAttentionBinder : public AttentionBinder {
public:
    using AttentionBinder::AttentionBinder;

    void resetPayload() override {
        AttentionBinder::resetPayload();
        mIsDemoStarted = false;
        mIsSold = false;
    }

    friend bool ai::handleGetItemMessage(const ksys::Message* message,
                                         RearmingAttentionBinder* binder, ksys::act::Actor* actor,
                                         ksys::act::Actor* item);

    /// Uses the action of the client if this is a dummy receiver.
    void selectActionCodeFromClients(ksys::act::Actor* actor);
    /// @param item  The actor is used if this is null.
    bool receiveItemMessage(const ksys::Message* message, ksys::act::Actor* actor,
                            ksys::act::Actor* item);
    bool handleGetItemDemo(const ksys::Message* message, ksys::act::Actor* actor,
                           ksys::act::Actor* item);

    /// Whether the event that shows the item was started.
    bool mIsDemoStarted = false;
    /// Whether the message was forwarded to the actor that sells the item.
    bool mIsSold = false;
};

/// Attaches the actor to the sender of the message that was received.
void attachToLinkedActorAndResetCarriedState(MessageReceiver* receiver, ksys::act::Actor* actor);

}  // namespace uking::act
