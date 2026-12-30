#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include "KingSystem/Utils/Types.h"
#include "KingSystem/XLink/xlinkHandles.h"

namespace ksys::xlink {

/// Effects and sounds for a chemical object (e.g. fire).
struct ChemicalEffects {
    static constexpr s32 cNumEffects = 21;

    ChemicalEffects();

    /// Moves the effects of another object into this instance.
    void moveFrom(ChemicalEffects* other);
    void fade();

    bool isActive(s32 idx) const { return isHandleActive(handles[idx].elink); }

    bool is_fading = false;
    /// Effects that have been requested.
    u32 mask = 0;
    s32 _8 = 0;
    sead::SafeArray<Handles, cNumEffects> handles;
};
KSYS_CHECK_SIZE_NX150(ChemicalEffects, 0x2b0);

}  // namespace ksys::xlink
