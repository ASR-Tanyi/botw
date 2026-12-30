#include "KingSystem/XLink/xlinkChemicalEffects.h"

namespace ksys::xlink {

ChemicalEffects::ChemicalEffects() = default;

void ChemicalEffects::moveFrom(ChemicalEffects* other) {
    mask = other->mask;
    for (s32 i = 0; i < cNumEffects; ++i) {
        handles[i] = other->handles[i];
        other->handles[i].elink.reset();
        other->handles[i].slink.reset();
    }
}

void ChemicalEffects::fade() {
    if (is_fading)
        return;

    is_fading = true;
    for (s32 i = 0; i < cNumEffects; ++i) {
        fadeHandle(handles[i].elink);
        fadeHandle(handles[i].slink);
    }
    mask = 0;
}

}  // namespace ksys::xlink
