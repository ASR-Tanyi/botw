#pragma once

#include "Game/Actor/actMessageReceiverBase.h"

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
    bool _38 = false;
};

class RearmingAttentionBinder : public AttentionBinder {
public:
    using AttentionBinder::AttentionBinder;

    void resetPayload() override {
        AttentionBinder::resetPayload();
        _39 = false;
        _3a = false;
    }

    bool _39 = false;
    bool _3a = false;
};

}  // namespace uking::act
