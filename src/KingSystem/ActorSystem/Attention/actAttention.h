#pragma once

#include <container/seadPtrArray.h>
#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>
#include <math/seadMathCalcCommon.h>
#include <prim/seadBitFlag.h>
#include <prim/seadEnum.h>
#include <prim/seadSafeString.h>
#include <prim/seadSizedEnum.h>
#include <random/seadGlobalRandom.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Thread/MessageTransceiverTxOnly.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Controller;
}

namespace ksys::act {

enum class AttType {
    Action = 0,
    Lock = 1,
    SwordSearch = 2,
    Attack = 3,
    Appeal = 4,
    JumpRide = 5,
    NameBalloon = 6,
    LookOnly = 7,
    Invalid = 8,
};

// Make sure to update AttActionType if this is changed
enum class AttActionCode {
    None = 0x1800000,
    Talk,
    Listen,
    Awake,
    Grab,
    Open,
    Pick,
    Catch,
    CheckCatch,
    CatchWeapon,
    Skin,
    Sleep,
    Sit,
    Lumber,
    Pushpull,
    Read,
    Check,
    Boot,
    BootPStop,
    Leave,
    Remind,
    Buy,
    Ride,
    Wakeboard,
    WakeboardRide,
    RideRito,
    RideZora,
    Cook,
    KillTime,
    Display,
    DisplayBow,
    DisplayShield,
    PickUp,
    Pray,
    PullOut,
    Waterfall,
    CommandWait,
    CommandCome,
    Thrust,
    Put,
    PickToEvent,
    Dummy,
};

// clang-format off
SEAD_ENUM(AttActionType, None,Talk,Listen,Awake,Grab,Open,Pick,Catch,CheckCatch,CatchWeapon,Skin,Sleep,Sit,Lumber,Pushpull,Read,Check,Boot,BootPStop,Leave,Remind,Buy,Ride,Wakeboard,WakeboardRide,RideRito,RideZora,Cook,KillTime,Display,DisplayBow,DisplayShield,PickUp,Pray,PullOut,Waterfall,CommandWait,CommandCome,Thrust,Put,PickToEvent,Dummy)
SEAD_ENUM(AttPriorityType, Default,Enemy,Npc,Obj,ObjLow,ObjMiddle,ObjHigh,Bullet)
// clang-format on

class AttClient;
class BaseProcAccessor;
class PlayerLink;

/// Manages the attention clients of all actors and determines which ones the player can currently
/// interact with.
class Attention {
    SEAD_SINGLETON_DISPOSER(Attention)
    Attention();
    virtual ~Attention();

public:
    using ClientArray = sead::FixedPtrArray<AttClient, 8>;

    void init();

    // region Lock-on

    bool hasLockOnTarget() const;
    bool getLockOnTarget(BaseProcLink* link) const;
    bool getLockOnTarget(BaseProcAccessor* accessor) const;
    bool getLockOnTargetFlags(u32* flags) const;
    bool isLockOnTarget(const AttClient* client) const;
    bool sub_7100D753B0() const;

    // endregion

    bool isActive(const AttClient* client) const;
    bool hasNoClients(AttType type) const;
    bool getTarget(AttType type, s32 idx, BaseProcLink* link) const;
    bool getTarget(AttType type, s32 idx, BaseProcAccessor* accessor) const;
    sead::SizedEnum<AttActionCode, u32> getTargetActionCode(AttType type, s32 idx) const;
    s32 getNumClients(AttType type) const;

    // region Action

    bool hasActionTarget() const;
    /// Returns AttActionCode::Dummy if there is no action target.
    sead::SizedEnum<AttActionCode, u32> getActionCode() const;
    bool getActionTarget(BaseProcLink* link) const;
    bool getActionTarget(BaseProcAccessor* accessor) const;
    /// Requests the current action to be triggered.
    void requestAction(void* user_data);
    /// Requests the current action to be triggered if it matches the specified action code.
    void requestAction(AttActionCode code, void* user_data);

    // endregion

    void addClient(AttClient* client);
    void removeClient(AttClient* client);

    void setPlayerLink(PlayerLink* link);
    void acquirePlayer(BaseProcAccessor* accessor) const;
    void setController(sead::Controller* controller);
    void setSomeFn(void* fn);
    void setPauseState(bool paused);

    void setFlags1_1();
    void set_d98(const BaseProcLink& link);
    void set_c4c(s32 value);
    bool checkFlags1_2() const;

    f32 get_c30() const;
    f32 get_c34() const;
    f32 get_c38() const;
    f32 get_c3c() const;

    static void getScoreRange(f32* min, f32* max);

    /// Returns a random number of frames between two activations of an Appeal client.
    f32 getRandomAppealInterval() const {
        const f32 interval = mAppealInterval;
        const f32 half_range = sead::Mathf::clampMin(mAppealIntervalRange, 0.0f) * 0.5f;
        const f32 min = sead::Mathf::clampMin(interval - half_range, 0.0f);
        const f32 max = sead::Mathf::clampMin(interval + half_range, 0.0f);
        if (min == max)
            return min;
        return sead::GlobalRandom::instance()->getF32Range(min, max);
    }

private:
    class MessageHandler : public MessageTransceiverTxOnly::IHandler {
    public:
        void handleAck(const MessageAck& ack) override;
    };

    static constexpr int NumTypes = 8;
    static constexpr int NumCores = 3;

    AttClient* getLockOnClient() const {
        return mLockOnState ? mClients[int(AttType::Lock)].front() : nullptr;
    }

    /// Returns the index of a client in the list of active clients, or -1 if it is not active.
    s32 getClientIdx(const AttClient* client) const;

    /// @param check_code Whether to look for a client with the specified action code
    AttClient* findActionClient(bool check_code, AttActionCode code) const;

    void removeFromPendingClients(AttClient* client);
    void sub_7100D74FEC(AttClient* client);
    void sub_7100D750E0(AttClient* client);
    void sub_7100D751D4(AttClient* client);

    /// Clients that will be processed the next time this is updated. One array per core and type.
    sead::SafeArray<sead::SafeArray<ClientArray, NumTypes>, NumCores> mPendingClients;
    sead::SafeArray<ClientArray, NumTypes> mClients;
    sead::SafeArray<ClientArray, NumCores> _a28;
    sead::SafeArray<ClientArray, NumCores> _b18;
    void* _c08 = nullptr;
    AttActionCode mLastActionCode = AttActionCode::None;
    f32 mTimeSinceLastAction = 0;
    sead::Controller* mController = nullptr;
    PlayerLink* mPlayerLink = nullptr;
    void* mSomeFn = nullptr;
    f32 _c30 = 2.0;
    f32 _c34 = 1.5;
    f32 _c38 = 1.0;
    f32 _c3c = 30.0;
    f32 _c40 = 0;
    f32 _c44 = 0;
    f32 _c48 = 4.0;
    s32 _c4c = 0;
    // TODO: three objects with virtual functions. Their constructors are in the same translation
    // unit as res::AttCheck.
    u8 _c50[0xd88 - 0xc50];
    f32 mAppealInterval = 60.0;
    f32 mAppealIntervalRange = 3.0;
    f32 _d90 = 0.3;
    sead::SafeArray<BaseProcLink, 2> _d98;
    AttActionCode mRequestedActionCode = AttActionCode::None;
    void* mRequestUserData = nullptr;
    MessageHandler mMessageHandler;
    MessageTransceiverTxOnly mMessageTransceiver{mMessageHandler};
    u8 mLockOnState = 0;
    sead::BitFlag8 mFlags1 = 0;
    sead::BitFlag8 mFlags2 = 0;
};
KSYS_CHECK_SIZE_NX150(Attention, 0xe28);

}  // namespace ksys::act
