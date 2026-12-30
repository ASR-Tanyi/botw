#pragma once

#include "eui/euiCheckButton.h"

namespace eui {

/// A button that can only be checked by pressing it.
class CheckKeepButton : public CheckButton {
public:
    const char* getClassName() const override;
    NN_RUNTIME_TYPEINFO(CheckButton)

    CheckKeepButton() = default;
    CheckKeepButton(const CheckKeepButton& other, LayoutEx* layout, sead::Heap* heap);
    ~CheckKeepButton() override = default;

    void Uncheck();

protected:
    void StartDown() override;
};
static_assert(sizeof(CheckKeepButton) == 0x78);

}  // namespace eui
