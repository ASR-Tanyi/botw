#pragma once

#include <atomic>
#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <thread/seadAtomic.h>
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

/// Data that is sent along with a message.
template <typename T>
class MessagePayload {
public:
    MessagePayload() = default;

    // NON_MATCHING: the address of BaseProcLink data is computed after the lock was taken
    void get(T* data) {
        mLock.lock();
        *data = mData;
        mLock.unlock();
    }

    void set(const T& data) {
        mLock.lock();
        mData = data;
        mLock.unlock();
    }

    void reset() {
        mLock.lock();
        mData.reset();
        mLock.unlock();
    }

    template <typename... Args>
    void setData(Args&&... args) {
        mLock.lock();
        mData.set(std::forward<Args>(args)...);
        mLock.unlock();
    }

    /// Access the data without locking.
    T& getData() { return mData; }
    const T& getData() const { return mData; }

protected:
    T mData{};
    MessagePayloadLock mLock;
};

/// The payload of messages that only refer to an actor.
class MessageLinkPayload : public MessagePayload<ksys::act::BaseProcLink> {
public:
    MessageLinkPayload() = default;
    explicit MessageLinkPayload(ksys::act::BaseProc* proc) { acquire(proc); }

    void acquire(ksys::act::BaseProc* proc) {
        mLock.lock();
        mData.acquire(proc, false);
        mLock.unlock();
    }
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
    bool _0 = true;
    s32 _4 = 0;
};

struct MessageBossBattleRoomRotateData {
    struct Rotation {
        f32 _0;
        f32 _4;
        f32 _8;
    };

    Rotation _0{};
    bool _c = false;
};

/// Used by several messages between the priest boss and its actors.
struct MessagePriestBossStateData {
    s32 state = 0;
    ksys::act::BaseProcLink sender;
};

}  // namespace uking::act
