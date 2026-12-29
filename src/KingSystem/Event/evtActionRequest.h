#pragma once

#include <basis/seadTypes.h>

namespace ksys::evt {

/// The user data of the messages that are sent to actors when an event wants them to do something.
// TODO: incomplete
class ActionRequest {
public:
    /// Called when an actor has not handled the message.
    void onFailure();

private:
    s32 mState;
    u8 _4[0xaf4 - 4];
    bool _af4;
    bool _af5;
};

}  // namespace ksys::evt
