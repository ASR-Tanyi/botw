#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadTypedBitFlag.h>
#include <thread/seadAtomic.h>

namespace uking::act {

/// Implements riding for animals and vehicles.
// TODO: incomplete
class RideableBase {
    SEAD_RTTI_BASE(RideableBase)
public:
    enum class Flag : u32 {
        IgnoreStickXLimitMaybe = 1 << 8,
    };

    virtual ~RideableBase();

    void setIgnoreStickXLimitMaybe() { mFlags.set(Flag::IgnoreStickXLimitMaybe); }
    void resetIgnoreStickXLimitMaybe() { mFlags.reset(Flag::IgnoreStickXLimitMaybe); }

protected:
    sead::TypedBitFlag<Flag, sead::Atomic<u32>> mFlags;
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

    RiderType getRiderType() const { return RiderType(mRiderType & 0xff); }

private:
    /* 0x00c */ u8 _c[0x188 - 0xc];
    /* 0x188 */ sead::Atomic<u32> mRiderType;
};

}  // namespace uking::act
