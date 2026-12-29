#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Utils/Thread/SpinLock.h"

namespace ksys {
class Message;
}

namespace ksys::act {

class Actor;
class IDamageManager;

/// What caused the last damage. A cause only replaces a less important one.
class DamageCause {
public:
    enum class Type : u16 {
        None = 0,
        Hot = 1,
        Cold = 2,
        Ice = 3,
        Poison = 4,
        Fire = 5,
        Electric = 6,
        Thunder = 7,
        Drown = 8,
        Fall = 9,
        _10 = 10,
        _11 = 11,
        _12 = 12,
    };
    enum class AttackerType : u16 {
        None = 0,
        Player = 1,
        Bomb = 2,
        GuardianBeam = 3,
        PressureObj = 4,
    };

    DamageCause() : DamageCause(Type::None) {}
    explicit DamageCause(Type type) : mType(u16(type)), mAttackerType(0) {}

    Type getType() const { return Type(mType); }
    AttackerType getAttackerType() const { return AttackerType(mAttackerType); }
    bool isElectric() const { return getType() == Type::Electric || getType() == Type::Thunder; }

    void setType(Type type) {
        if (getType() < type)
            mType = u16(type);
    }
    void setAttackerType(AttackerType type) {
        if (getAttackerType() < type)
            mAttackerType = u16(type);
    }

private:
    u32 mType : 16;
    u32 mAttackerType : 16;
};

/// Extra data that is passed to damage callbacks.
class DamageCallbackDataBase {
    SEAD_RTTI_BASE(DamageCallbackDataBase)
};

class DamageCallback {
    SEAD_RTTI_BASE(DamageCallback)
public:
    virtual ~DamageCallback();
    virtual void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
                      DamageCallbackDataBase* data) = 0;

    DamageCallback* mPrev = nullptr;
    DamageCallback* mNext = nullptr;
    IDamageManager* mDamageManager = nullptr;
    u32 mEventId = 0;
};

class Struct20Base {
    SEAD_RTTI_BASE(Struct20Base)

public:
    virtual ~Struct20Base() = default;

    virtual void reset();
    virtual void combineMaybe(Struct20Base* other);
};

class IDamageManager {
public:
    explicit IDamageManager(Actor* actor) : mActor(actor) {}

    SEAD_RTTI_BASE(IDamageManager)

    virtual ~IDamageManager() = default;

    virtual u32 getDamage() = 0;
    virtual s32 getField48() = 0;
    virtual s32 getMinDmg() = 0;
    virtual s32 getField50() = 0;
    virtual s32 getField54() = 0;
    virtual bool checkDamageFlags(s32 flag) = 0;
    virtual DamageCause getCause() = 0;
    virtual void addDamageCallback(s32 eventId, DamageCallback* callback);
    virtual void removeDamageCallback(DamageCallback* callback);
    virtual f32 getStasisBlowPowerRatio() = 0;
    virtual bool getStasisBlowVelocity(sead::Vector3f* velocity) = 0;
    virtual bool applyDamage(s32& life) = 0;
    virtual bool handleMessage(const Message& message) = 0;
    /// See uking::act::StasisDamageRecords.
    virtual void accumulateStasisBlowVelocity(const sead::Vector3f& velocity,
                                              const sead::Vector3f& pos, bool a3, bool a4, bool a5,
                                              s32 attack_type) = 0;
    virtual s32 getNumCallbacks() = 0;
    virtual bool initCallbacks(sead::Heap* heap) = 0;
    virtual void resetDamage() = 0;

    void combineStruct20(Struct20Base* data) {
        if (!mStruct20_a)
            return;
        mStruct20Lock.lock();
        mStruct20_a->combineMaybe(data);
        mStruct20Lock.unlock();
    }

    void clearCallbacks();
    void freeCallbacks();
    void callDamageCallbacks(s32 event_id, u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
                             DamageCallbackDataBase* data);

    // Sturct20 for Damage receive/send?
    Struct20Base* mStruct20_a = nullptr;
    Struct20Base* mStruct20_b = nullptr;

    Actor* mActor = nullptr;

    sead::Buffer<DamageCallback*> mCallbacks{};

    // Callback status flags?
    util::SpinLock mStruct20Lock;
    s8 mField_34 = 0;
};

inline DamageCallback::~DamageCallback() {
    if (mDamageManager)
        mDamageManager->removeDamageCallback(this);
}

}  // namespace ksys::act
