#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadTypedBitFlag.h>

namespace ksys::act {

/// Extra parameters for dropping a weapon.
struct WeaponDropOption {
    SEAD_RTTI_BASE(WeaponDropOption)
public:
    enum class Flag : u8 {
        /// Whether to remember the actor who drops the weapon.
        KeepParentLink = 1,
        _2 = 2,
        _4 = 4,
    };

    virtual ~WeaponDropOption() = default;

    sead::TypedBitFlag<Flag> flags;
};

}  // namespace ksys::act
