#include "eui/euiNormalButton.h"

namespace eui {

const char* NormalButton::getClassName() const {
    return "NormalButton";
}

NormalButton::NormalButton(const NormalButton& other, LayoutEx* layout, sead::Heap* heap) {
    CloneImpl_(other, layout, heap);
}

}  // namespace eui
