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
    ~Rideable() override;
};

}  // namespace uking::act
