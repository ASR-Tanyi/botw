#pragma once

#include <basis/seadTypes.h>
#include <prim/seadBitFlag.h>

namespace ksys::act {
class Chemical;
}

namespace uking::act {

struct SensorAttackInfo;

/// Information about an attack that applies a chemical element to an actor.
struct ChemicalAttackInfo {
    // The names are based on how the result is used by CommonDamageStatus.
    enum class Result {
        Invalid = 0,
        Effective = 1,
        Ineffective = 2,
        _3 = 3,
    };

    /// See DamageStatus::StatusType.
    s32 status = 0;
    s32 level = 0;
    s32 power = 0;
    Result result = Result::Invalid;
    sead::BitFlag32 attack_attr;
    s32 attack_info_idx = -1;
    /// Whether the damage of the attack is also applied (instead of only the element).
    bool has_damage = false;
};

struct ChemicalAttackOptions {
    bool force_effective;
    bool ignore_flags_maybe;
    bool is_shield_conductive;
};

// 0x0000007100739634
bool getAttackChemicalElementInfo(ChemicalAttackInfo* out, const ksys::act::Chemical* chemical,
                                  SensorAttackInfo* attack_info,
                                  const ChemicalAttackOptions* options);

}  // namespace uking::act
