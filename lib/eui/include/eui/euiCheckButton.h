#pragma once

#include "eui/euiAnimButton.h"

namespace eui {

/// A button that can be checked and unchecked.
class CheckButton : public AnimButton {
public:
    const char* getClassName() const override;
    NN_RUNTIME_TYPEINFO(AnimButton)

    CheckButton() : mIsCheckEnabled(true) {}
    CheckButton(const CheckButton& other, LayoutEx* layout, sead::Heap* heap);
    ~CheckButton() override = default;

    void Build(const nn::ui2d::ControlSrc& src, LayoutEx* layout) override;

    bool IsChecked() const { return mIsChecked; }
    bool IsCheckEnabled() const { return mIsCheckEnabled; }

protected:
    bool UpdateDown() override;
    void StartDown() override;

    /* 0x68 */ bool mIsChecked = false;
    /* 0x69 */ bool mIsCheckEnabled;
    /* 0x70 */ Animator* mCheckAnim = nullptr;
};
static_assert(sizeof(CheckButton) == 0x78);

}  // namespace eui
