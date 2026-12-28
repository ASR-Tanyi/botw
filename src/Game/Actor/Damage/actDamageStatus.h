#pragma once

#include <basis/seadTypes.h>
#include <heap/seadHeap.h>
#include <prim/seadBitFlag.h>
#include <prim/seadRuntimeTypeInfo.h>

namespace ksys {
class Message;
}

namespace ksys::act {
class Actor;
}

namespace uking::act {

/// Keeps track of status effects such as being frozen or on fire.
// FIXME: figure out the remaining return types and parameters
class DamageStatus {
    SEAD_RTTI_BASE(DamageStatus)
public:
    enum { NumStatusTypes = 12 };

    virtual ~DamageStatus();
    virtual void m4();
    virtual void reset();
    virtual void update();
    virtual void updateFromActor();
    virtual bool receiveMessage(const ksys::Message& message);
    virtual bool isStatusUpdateSuspended();
    virtual void updateStatus();
    virtual void setChemicalImmune();
    virtual void startStatus();
    virtual void endStatus(s32 type);

    // 0x00000071006dfa04
    void setInvincible(bool invincible);
    void setFlag2(bool on) { _a = on ? _a.getDirect() | 2 : _a.getDirect() & ~2; }
    bool hasStatus(u16 type) const { return mActiveStatuses.isOnBit(type); }
    bool hasAnyStatus(u32 mask) const { return mActiveStatuses.isOn(mask); }

protected:
    /* 0x08 */ sead::BitFlag16 mActiveStatuses;
    /* 0x0a */ sead::BitFlag8 _a;
    /* 0x10 */ ksys::act::Actor* mActor;
};

// TODO: incomplete
class CommonDamageStatus : public DamageStatus {
    SEAD_RTTI_OVERRIDE(CommonDamageStatus, DamageStatus)
public:
    // 0x00000071006d1d48
    f32 getIceBreakDamageRatio();
    // 0x00000071006d1d7c
    bool isIceBreakableByAtk();
    // 0x00000071006d1da0
    bool isElecCancelableByAtk();
};

}  // namespace uking::act
