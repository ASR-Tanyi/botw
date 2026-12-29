#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <prim/seadBitFlag.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace evfl {
struct ActionArg;
}

namespace ksys::evt {

/// Keeps track of an action that is performed by an actor for an event. This is also the user data
/// of the messages that are sent to actors when an event wants them to do something.
// TODO: incomplete
class ActionContext {
public:
    // FIXME: figure out what the states are.
    enum class Status : s32 {
        None = 0,
        _1 = 1,
        _2 = 2,
        _3 = 3,
        _4 = 4,
        _5 = 5,
        _6 = 6,
        _7 = 7,
        _8 = 8,
    };

    ActionContext();

    /// These send the action to an actor.
    void sendActionMessage(act::BaseProcLink* actor);
    void sendOneShotActionMessage(act::BaseProcLink* actor);

    void setStatus2(const evfl::ActionArg& arg);
    void setStatus1(const evfl::ActionArg& arg);
    void setStatus1ForOneShot(const evfl::ActionArg& arg);

    /// @return whether the action is finished.
    bool finish(bool x);
    bool cancel();

    void resetNumParams();
    void onReceived();
    void reset();
    void sub_7100DA56C4();
    void onCancelled();
    /// Called when an actor has not handled the message.
    void onFailure();

    Status getStatus() const { return mStatus; }
    /// Whether the action has not been started or has been finished.
    bool isInactive() const { return mStatus == Status::None || mStatus >= Status::_5; }
    bool isFlag8Set() const { return mFlags.isOn(8); }
    void setFlag8() { mFlags.set(8); }
    bool isFlag20Set() const { return mFlags.isOn(0x20); }

private:
    enum class Type : s32 {
        Action = 0,
        OneShotAction = 1,
        Query = 2,
    };

    struct Param {
        u32 type;
        act::BaseProcLink link;
        u8 _18[0x28 - 0x18];
        s32 _28 = -1;
        s32 _2c = -1;
        void* _30 = nullptr;
        void* _38 = nullptr;
        u8 _40[0x50 - 0x40];
    };

    Status mStatus;
    sead::FixedSafeString<32> mName;
    s32 _40;
    f32 _44;
    s32 _48;
    Type mType;
    sead::SafeArray<Param, 32> mParams;
    s32 mNumParams = 0;
    void* _a58;
    sead::FixedSafeString<48> _a60;
    sead::FixedSafeString<48> _aa8;
    s32 _af0;
    sead::BitFlag16 mFlags;
};
KSYS_CHECK_SIZE_NX150(ActionContext, 0xaf8);

}  // namespace ksys::evt
