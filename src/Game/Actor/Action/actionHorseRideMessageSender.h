#pragma once

#include <math/seadVector.h>
#include <thread/seadCriticalSection.h>
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::action {

// Messages that a rider sends to its horse.

/// Message data that is protected by a critical section.
template <typename T>
struct HorseRideMessagePayload {
    sead::CriticalSection critical_section;
    T data;
};

struct HorseRideMessageVectorPayload {
    void set(const sead::Vector3f& new_data) {
        critical_section.lock();
        data.e = new_data.e;
        critical_section.unlock();
    }

    sead::CriticalSection critical_section;
    sead::Vector3f data;
};

class MessageSenderHorseRideMoveTo : public act::MessageSender {
public:
    explicit MessageSenderHorseRideMoveTo(ksys::act::Actor* actor)
        : MessageSender(actor, ksys::MessageType(0x3800003)) {}
    void* getUserData() override { return &mPayload; }

    HorseRideMessageVectorPayload mPayload;
};

class MessageSenderHorseRideTurn : public act::MessageSender {
public:
    explicit MessageSenderHorseRideTurn(ksys::act::Actor* actor)
        : MessageSender(actor, ksys::MessageType(0x3800005)) {}
    void* getUserData() override { return &mPayload; }

    HorseRideMessageVectorPayload mPayload;
};

class MessageSenderHorseRideCharge : public act::MessageSender {
public:
    struct Data {
        ksys::act::BaseProcLink target;
        s32 _10 = 0;
    };

    explicit MessageSenderHorseRideCharge(ksys::act::Actor* actor)
        : MessageSender(actor, ksys::MessageType(0x3800006)) {}
    void* getUserData() override { return &mPayload; }

    void setTarget(const ksys::act::BaseProcLink& target, s32 value) {
        mPayload.critical_section.lock();
        mPayload.data.target = target;
        mPayload.data._10 = value;
        mPayload.critical_section.unlock();
    }

    HorseRideMessagePayload<Data> mPayload;
};

class MessageSenderHorseRideStop : public act::MessageSender {
public:
    explicit MessageSenderHorseRideStop(ksys::act::Actor* actor)
        : MessageSender(actor, ksys::MessageType(0x3800007)) {}
    void* getUserData() override { return nullptr; }
};

class MessageSenderHorseRideChase : public act::MessageSender {
public:
    struct Data {
        ksys::act::BaseProcLink target;
        f32 keep_dist = 0;
    };

    explicit MessageSenderHorseRideChase(ksys::act::Actor* actor)
        : MessageSender(actor, ksys::MessageType(0x3800008)) {}
    void* getUserData() override { return &mPayload; }

    void setTarget(const ksys::act::BaseProcLink& target, f32 keep_dist) {
        mPayload.critical_section.lock();
        mPayload.data.target = target;
        mPayload.data.keep_dist = keep_dist;
        mPayload.critical_section.unlock();
    }

    HorseRideMessagePayload<Data> mPayload;
};

class MessageSenderHorseRideCancel : public act::MessageSender {
public:
    explicit MessageSenderHorseRideCancel(ksys::act::Actor* actor)
        : MessageSender(actor, ksys::MessageType(0x380000a)) {}
    void* getUserData() override { return nullptr; }
};

class MessageSenderHorseRideSetGear : public act::MessageSender {
public:
    explicit MessageSenderHorseRideSetGear(ksys::act::Actor* actor)
        : MessageSender(actor, ksys::MessageType(0x380000b)) {}
    void* getUserData() override { return reinterpret_cast<void*>(s64(mGear)); }

    s32 mGear = 0;
};

class MessageSenderHorseRideGearZero : public act::MessageSender {
public:
    explicit MessageSenderHorseRideGearZero(ksys::act::Actor* actor)
        : MessageSender(actor, ksys::MessageType(0x380000c)) {}
    void* getUserData() override { return nullptr; }
};

class MessageSenderHorseRideAngryGear1 : public act::MessageSender {
public:
    explicit MessageSenderHorseRideAngryGear1(ksys::act::Actor* actor)
        : MessageSender(actor, ksys::MessageType(0x380000d)) {}
    void* getUserData() override { return nullptr; }
};

}  // namespace uking::action
