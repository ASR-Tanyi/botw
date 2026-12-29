#pragma once

#include <basis/seadTypes.h>
#include <prim/seadBitFlag.h>
#include <prim/seadEnum.h>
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

/// The type of an animal (or of a vehicle).
struct AnimalType {
    explicit AnimalType(s32 value_) : value(value_) {}
    s32 value;
};

/// Implements riding for animals and vehicles.
// TODO: incomplete
class RideableBase {
    SEAD_RTTI_BASE(RideableBase)
public:
    /// Plays the animations of a rideable.
    // TODO: incomplete
    class ASController {
    public:
        /// Returns the gear that has been requested (if any) or the current one.
        Gear getCurrentGearMaybe() const {
            return Gear(mRequestedGear == 0 ? mGear : mRequestedGear);
        }

    private:
        /* 0x00 */ ksys::as::ASList* mASList;
        /* 0x08 */ u8 mGearType;
        /* 0x09 */ u8 mGear;
        /* 0x0a */ u8 mRequestedGearType;
        /* 0x0b */ u8 mRequestedGear;
        /* 0x0c */ u8 _c[0x24 - 0xc];
        /* 0x24 */ f32 _24;
        /* 0x28 */ u8 _28[0x58 - 0x28];
    };

    enum class Flag : u32 {
        IgnoreStickXLimitMaybe = 1 << 8,
    };

    virtual ~RideableBase();
    // FIXME: types and names
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual void m7();
    virtual void m8();
    virtual void m9();
    virtual void m10();
    virtual void m11();
    virtual void m12();
    virtual void m13();
    virtual void m14();
    virtual void m15();
    virtual void m16();

    void setIgnoreStickXLimitMaybe() { mFlags.set(Flag::IgnoreStickXLimitMaybe); }
    void resetIgnoreStickXLimitMaybe() { mFlags.reset(Flag::IgnoreStickXLimitMaybe); }

protected:
    sead::TypedBitFlag<Flag, sead::Atomic<u32>> mFlags;
};

/// Links a rideable actor to its rider.
class RideableProcLink {
public:
    // clang-format off
    SEAD_ENUM(RiderType, None, Player, Enemy, NPC)
    // clang-format on

    explicit RideableProcLink();
    virtual ~RideableProcLink();

    u32 getRideState() const { return mRideState; }
    RiderType getRiderType() const { return RiderType(mRideState & 0xff); }
    u32 getC() const { return _c; }
    u32 getFlags() const { return mFlags; }

    // 0x0000007100e8bff4
    bool isActiveHorse() const;
    // 0x0000007100e8c03c
    AnimalType getRiddenAnimalType() const;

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
    // FIXME: types and names
    virtual void m17();
    virtual void m18();
    virtual void m19();
    virtual void m20();
    virtual void m21();
    virtual void m22();
    virtual Gear m23();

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

// 0x0000007100e786f0
void playASByName(RideableBase::ASController* controller, const sead::SafeString& name);
/// @param gear Clamped to the highest available gear
// 0x0000007100e63224
void setAnimalGear(Rideable* rideable, GearType type, Gear gear);


}  // namespace uking::act
