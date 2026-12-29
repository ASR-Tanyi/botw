#pragma once

#include <atomic>
#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadSafeString.h>
#include <thread/seadAtomic.h>
#include <type_traits>
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::act {

/// A simple spin lock that protects the data of messages, because the sender and the receiver can
/// be processed on different threads.
class MessagePayloadLock {
public:
    void lock() {
        while (mState == 1) {
        }
        while (!mState.compareExchange(0, 1)) {
        }
    }

    void unlock() {
        std::atomic_thread_fence(std::memory_order_seq_cst);
        while (!mState.compareExchange(1, 0)) {
        }
    }

private:
    sead::Atomic<u32> mState = 0;
};

/// The lock can be stored in the tail padding of the data if the data is a base class.
// Links do not have any padding, and functions that copy them only match if they are a member.
template <typename T, bool UseBaseClass = std::is_class<T>::value &&
                                          !std::is_same<T, ksys::act::BaseProcLink>::value>
struct MessagePayloadData : T {
    MessagePayloadData() : T{} {}
    T& getData() { return *this; }
    const T& getData() const { return *this; }
};

template <typename T>
struct MessagePayloadData<T, false> {
    T& getData() { return data; }
    const T& getData() const { return data; }

    T data{};
};

/// Data that is sent along with a message.
template <typename T>
class MessagePayload : protected MessagePayloadData<T> {
public:
    MessagePayload() = default;

    // NON_MATCHING: the address of BaseProcLink data is computed after the lock was taken
    void get(T* data) {
        mLock.lock();
        *data = getData();
        mLock.unlock();
    }

    void set(const T& data) {
        mLock.lock();
        getData() = data;
        mLock.unlock();
    }

    void reset() {
        mLock.lock();
        getData().reset();
        mLock.unlock();
    }

    template <typename... Args>
    void setData(Args&&... args) {
        mLock.lock();
        getData().set(std::forward<Args>(args)...);
        mLock.unlock();
    }

    /// Access the data without locking.
    using MessagePayloadData<T>::getData;

protected:
    MessagePayloadLock mLock;
};

/// The payload of messages that only refer to an actor.
class MessageLinkPayload : public MessagePayload<ksys::act::BaseProcLink> {
public:
    MessageLinkPayload() = default;
    explicit MessageLinkPayload(ksys::act::BaseProc* proc) { acquire(proc); }

    void acquire(ksys::act::BaseProc* proc) {
        mLock.lock();
        getData().acquire(proc, false);
        mLock.unlock();
    }
};

/// The payload of the messages that are sent when a weapon is caught.
class MessageCatchWeaponPayload {
public:
    MessageCatchWeaponPayload();
    void get(MessageCatchWeaponPayload* other);
    void set(ksys::act::BaseProc* proc);

private:
    ksys::act::BaseProcLink mLink;
    MessagePayloadLock mLock;
};

/// The payload of the messages that are sent when something is pulled out of the ground.
class MessagePullOutPayload {
public:
    MessagePullOutPayload();
    void get(MessagePullOutPayload* other);
    void set(ksys::act::BaseProc* proc);
    const ksys::act::BaseProcLink& getLink() const { return mLink; }

private:
    ksys::act::BaseProcLink mLink;
    MessagePayloadLock mLock;
};

class MessagePriestBossIronBallStatePayload {
public:
    void get(MessagePriestBossIronBallStatePayload* other);

private:
    MessagePayloadLock mLock;
    s32 _4 = 0;
    s32 _8 = 0;
};

struct MessageBlowOffSpinData {
    MessageBlowOffSpinData& operator=(const MessageBlowOffSpinData& other) {
        _0 = other._0;
        _c = other._c;
        _10 = other._10;
        return *this;
    }

    void reset() {
        _0 = sead::Vector3f::zero;
        _c = 0.0f;
        _10 = false;
    }

    sead::Vector3f _0 = sead::Vector3f::zero;
    f32 _c = 0.0f;
    bool _10 = false;
};

struct MessageCreateAtMtxData {
    MessageCreateAtMtxData& operator=(const MessageCreateAtMtxData& other) {
        time = other.time;
        mtx = other.mtx;
        return *this;
    }

    sead::Matrix34f mtx = sead::Matrix34f::ident;
    s32 time = 0;
};

struct MessageOnBoardDataMaybe {
    MessageOnBoardDataMaybe() {}

    bool is_on_board;
};

struct MessageNestSwarmData {
    ksys::act::BaseProcLink _0;
    ksys::act::BaseProcLink sender;
    sead::Vector3f _20 = sead::Vector3f::zero;
    sead::Vector3f _2c = sead::Vector3f::zero;
};

struct MessageEnemyNoticeData {
    void set(const ksys::act::BaseProcLink* target_, ksys::act::BaseProc* sender_, s32 a20, s32 a24,
             const sead::Vector3f& pos, sead::BitFlag8 a34) {
        if (target_)
            target = *target_;
        else
            target.reset();
        sender.acquire(sender_, false);
        _20 = a20;
        _24 = a24;
        target_pos = pos;
        _34 = a34;
    }

    MessageEnemyNoticeData& operator=(const MessageEnemyNoticeData& other) {
        target = other.target;
        sender = other.sender;
        _24 = other._24;
        _20 = other._20;
        target_pos = other.target_pos;
        _34 = other._34;
        return *this;
    }

    void reset() {
        _20 = 0x7fffffff;
        _24 = 0;
        target_pos.set(sead::Vector3f::zero);
        sender.reset();
        target.reset();
        _34.makeAllZero();
    }

    ksys::act::BaseProcLink target;
    ksys::act::BaseProcLink sender;
    s32 _20 = 0x7fffffff;
    s32 _24 = 0;
    sead::Vector3f target_pos = sead::Vector3f::zero;
    sead::BitFlag8 _34;
};

struct MessagePreyDeadData {
    MessagePreyDeadData& operator=(const MessagePreyDeadData& other) {
        prey = other.prey;
        _10.set(other._10);
        _1c.set(other._1c);
        return *this;
    }

    ksys::act::BaseProcLink prey;
    sead::Vector3f _10;
    sead::Vector3f _1c;
};

struct MessageAttackerNoticeData {
    ksys::act::BaseProcLink _0;
    ksys::act::BaseProcLink _10;
    sead::Matrix34f _20 = sead::Matrix34f::ident;
};

struct MessageTrapActivateOrderData {
    ksys::act::BaseProcLink _0;
    ksys::act::BaseProcLink _10;
};

struct MessageBallOperateDataMaybe {
    MessageBallOperateDataMaybe& operator=(const MessageBallOperateDataMaybe& other) {
        _0 = other._0;
        _10 = other._10;
        _20 = other._20;
        _44 = other._44;
        _48 = other._48;
        _2c = other._2c;
        _38 = other._38;
        _4c = other._4c;
        return *this;
    }

    void set(ksys::act::BaseProc* sender, const ksys::act::BaseProcLink& target,
             const sead::Vector3f& pos, const sead::Vector3f& a4, const sead::Vector3f& a5, s32 a6,
             s32 a7, s32 a8) {
        _0.acquire(sender, false);
        _10 = target;
        _44 = a6;
        _20 = pos;
        _2c = a4;
        _38 = a5;
        _48 = a7;
        _4c = a8;
    }

    ksys::act::BaseProcLink _0;
    ksys::act::BaseProcLink _10;
    sead::Vector3f _20 = sead::Vector3f::zero;
    sead::Vector3f _2c;
    sead::Vector3f _38;
    s32 _44 = 0;
    s32 _48 = 0;
    s32 _4c = 0;
};

struct MessagePriestBossBananaModeData {
    MessagePriestBossBananaModeData& operator=(const MessagePriestBossBananaModeData& other) {
        _0 = other._0;
        _4 = other._4;
        return *this;
    }

    bool _0 = true;
    s32 _4 = 0;
};

struct MessageBossBattleRoomRotateData {
    struct Rotation {
        f32 _0;
        f32 _4;
    };

    MessageBossBattleRoomRotateData& operator=(const MessageBossBattleRoomRotateData& other) {
        _0 = other._0;
        _8 = other._8;
        _c = other._c;
        return *this;
    }

    Rotation _0{};
    f32 _8 = 0.0f;
    bool _c = false;
};

/// Used by several messages between the priest boss and its actors.
struct MessagePriestBossStateData {
    s32 state = 0;
    ksys::act::BaseProcLink sender;
};

struct MessagePriestBossIronBallCtrlData {
    MessagePriestBossIronBallCtrlData& operator=(const MessagePriestBossIronBallCtrlData& other) {
        _0 = other._0;
        _4 = other._4;
        _8 = other._8;
        _c = other._c;
        return *this;
    }

    s32 _0 = 0;
    s32 _4 = 0;
    s32 _8 = 0;
    s32 _c = 0;
};

class MessagePriestBossIronBallCtrlPayload
    : public MessagePayload<MessagePriestBossIronBallCtrlData> {
public:
    void get(MessagePriestBossIronBallCtrlPayload* other) {
        mLock.lock();
        other->getData() = getData();
        other->_14 = _14;
        other->mSender = mSender;
        mLock.unlock();
    }

    const ksys::act::BaseProcLink& getSender() const { return mSender; }

private:
    s32 _14 = 0;
    ksys::act::BaseProcLink mSender;
};

struct MessagePriestBossPhaseEndStateData {
    MessagePriestBossPhaseEndStateData& operator=(const MessagePriestBossPhaseEndStateData& other) {
        _0 = other._0;
        _4 = other._4;
        sender = other.sender;
        return *this;
    }

    s32 _0 = 0;
    s32 _4 = 0;
    ksys::act::BaseProcLink sender;
};

struct MessagePriestBossCloneCtrlData {
    MessagePriestBossCloneCtrlData& operator=(const MessagePriestBossCloneCtrlData& other) {
        _0 = other._0;
        _18 = other._18;
        sender = other.sender;
        return *this;
    }

    s32 _0 = 0;
    ksys::act::BaseProcLink sender;
    bool _18 = false;
};

struct MessagePriestBossCloneBulletThrowData {
    MessagePriestBossCloneBulletThrowData&
    operator=(const MessagePriestBossCloneBulletThrowData& other) {
        _0 = other._0;
        sender = other.sender;
        _18 = other._18;
        _28 = other._28;
        _2c = other._2c;
        _30 = other._30;
        return *this;
    }

    s32 _0 = 0;
    ksys::act::BaseProcLink sender;
    ksys::act::BaseProcLink _18;
    s32 _28 = 0;
    s32 _2c = 0;
    s32 _30 = 0;
};

class MessagePriestBossCloneBulletThrowPayload
    : public MessagePayload<MessagePriestBossCloneBulletThrowData> {
public:
    void get(MessagePriestBossCloneBulletThrowPayload* other) {
        mLock.lock();
        other->getData() = getData();
        other->_38 = _38;
        mLock.unlock();
    }

private:
    s32 _38 = 0;
};

struct MessageLaunchUpData {
    MessageLaunchUpData& operator=(const MessageLaunchUpData& other) {
        sender = other.sender;
        _10 = other._10;
        _14 = other._14;
        _18 = other._18;
        return *this;
    }

    ksys::act::BaseProcLink sender;
    f32 _10 = 0.0f;
    f32 _14 = 0.0f;
    f32 _18 = 0.0f;
};

struct MessageFortressDanceData {
    ksys::act::BaseProcLink sender;
    s32 _10 = 0;
};

/// The parameters of the rings that follow Thunderblight Ganon.
struct MessageFollowRingCtrlDataMaybe {
    MessageFollowRingCtrlDataMaybe& operator=(const MessageFollowRingCtrlDataMaybe& other) {
        _0 = other._0;
        _8 = other._8;
        _18 = other._18;
        _28 = other._28;
        _58 = other._58;
        _5c = other._5c;
        _60 = other._60;
        _64 = other._64;
        _68 = other._68;
        _6c = other._6c;
        _70 = other._70;
        _74 = other._74;
        _78 = other._78;
        _7c = other._7c;
        _80 = other._80;
        _84 = other._84;
        _88 = other._88;
        _8c = other._8c;
        _90 = other._90;
        _98 = other._98;
        return *this;
    }

    s32 _0 = 0;
    ksys::act::BaseProcLink _8;
    sead::SafeString _18;
    sead::Matrix34f _28 = sead::Matrix34f::ident;
    s32 _58 = 0;
    f32 _5c = 0.0f;
    f32 _60 = 0.0f;
    f32 _64 = 0.0f;
    f32 _68 = 0.0f;
    f32 _6c = 0.0f;
    f32 _70 = 0.0f;
    f32 _74 = 0.0f;
    f32 _78 = 0.0f;
    f32 _7c = 0.0f;
    f32 _80 = 0.0f;
    f32 _84 = 0.0f;
    f32 _88 = 0.0f;
    f32 _8c = 0.0f;
    f32 _90 = 0.0f;
    s32 _94;
    bool _98 = false;
};

}  // namespace uking::act
