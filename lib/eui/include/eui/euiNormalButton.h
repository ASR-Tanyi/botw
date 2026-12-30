#pragma once

#include "eui/euiAnimButton.h"

namespace eui {

class NormalButton : public AnimButton {
public:
    const char* getClassName() const override;
    NN_RUNTIME_TYPEINFO(AnimButton)

    NormalButton() = default;
    NormalButton(const NormalButton& other, LayoutEx* layout, sead::Heap* heap);
    ~NormalButton() override = default;
};

}  // namespace eui
