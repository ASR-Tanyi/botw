#pragma once

#include <basis/seadTypes.h>
#include <prim/seadBitFlag.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include <prim/seadTypedBitFlag.h>
#include <thread/seadAtomic.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace ksys::act {
class Actor;
class ActorLinkConstDataAccess;
}  // namespace ksys::act

namespace ksys::as {
class ASList;
}

namespace uking::act {

/// Implements riding for animals and vehicles.
// TODO: incomplete
class RideableBase {
    SEAD_RTTI_BASE(RideableBase)
public:
    /// Plays the animations of a rideable.
    // TODO: incomplete
    class ASController {
    private:
        /* 0x00 */ ksys::as::ASList* mASList;
        /* 0x08 */ u8 _8[0x24 - 0x8];
        /* 0x24 */ f32 _24;
        /* 0x28 */ u8 _28[0x58 - 0x28];
    };

    enum class Flag : u32 {
        IgnoreStickXLimitMaybe = 1 << 8,
    };

    virtual ~RideableBase();

    void setIgnoreStickXLimitMaybe() { mFlags.set(Flag::IgnoreStickXLimitMaybe); }
    void resetIgnoreStickXLimitMaybe() { mFlags.reset(Flag::IgnoreStickXLimitMaybe); }

protected:
    sead::TypedBitFlag<Flag, sead::Atomic<u32>> mFlags;
};

/// Links a rideable actor to its rider.
class RideableProcLink {
public:
    explicit RideableProcLink();
    virtual ~RideableProcLink();

    u32 getRideState() const { return mRideState; }
    u32 getC() const { return _c; }
    u32 getFlags() const { return mFlags; }

    // 0x0000007100e8bff4
    bool isActiveHorse() const;
    // 0x0000007100e8c03c
    s32 getRiddenAnimalType() const;

private:
    /* 0x08 */ sead::Atomic<u32> mRideState;
    /* 0x0c */ u32 _c = 0;
    /* 0x10 */ sead::Atomic<u32> mFlags;
    /* 0x18 */ ksys::act::Actor* mActor = nullptr;
    /* 0x20 */ ksys::act::BaseProcLink mRiderLink;
    /* 0x30 */ void* _30 = nullptr;
    /* 0x38 */ u32 _38 = 0;
};

// TODO: incomplete
class Rideable : public RideableBase {
    SEAD_RTTI_OVERRIDE(Rideable, RideableBase)
public:
    enum class RiderType : u8 {
        Player = 1,
        Enemy = 2,
        NPC = 3,
    };

    ~Rideable() override;

    ASController& getASController() { return mASController; }
    const RideableProcLink& getProcLink() const { return mProcLink; }
    bool isFlag400OnMaybe() const { return mProcLink.getRideState() & 0x400; }
    RiderType getRiderType() const { return RiderType(mProcLink.getRideState() & 0xff); }

private:
    /* 0x00c */ u8 _c[0x18 - 0xc];
    /* 0x018 */ ASController mASController;
    /* 0x070 */ u8 _70[0x180 - 0x70];
    /* 0x180 */ RideableProcLink mProcLink;
};

/// The gait of an animal, for instance.
struct Gear {
    explicit Gear(s32 value_) : value(value_) {}
    s32 value;
};

/// Determines which animations are used for a gear.
struct GearType {
    explicit GearType(s32 value_) : value(1 <= value_ && value_ <= 5 ? value_ : 0) {}
    s32 value;
};

// 0x0000007100e786f0
void playASByName(RideableBase::ASController* controller, const sead::SafeString& name);
/// @param gear Clamped to the highest available gear
// 0x0000007100e63224
void setAnimalGear(Rideable* rideable, GearType type, Gear gear);

// 0x0000007100d14598
s32 getRiddenAnimalTypeFromAccess(const ksys::act::ActorLinkConstDataAccess& accessor);

}  // namespace uking::act
