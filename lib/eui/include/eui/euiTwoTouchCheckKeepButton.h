#pragma once

#include "eui/euiCheckKeepButton.h"

namespace eui {

/// A button that has to be touched twice: once to select it and once to check it.
class TwoTouchCheckKeepButton : public CheckKeepButton {
public:
    const char* getClassName() const override;
    NN_RUNTIME_TYPEINFO(CheckKeepButton)

    TwoTouchCheckKeepButton();
    TwoTouchCheckKeepButton(const TwoTouchCheckKeepButton& other, LayoutEx* layout,
                            sead::Heap* heap);
    ~TwoTouchCheckKeepButton() override = default;

    bool HitTest(const sead::Vector2f& pos) const override;
    void ActivateByBoxCursor() override;
    void InactivateByBoxCursor() override;

protected:
    bool ProcessCancel() override;
    bool UpdateDown() override;
    bool UpdateCancel() override;
    void StartDown() override;
    void StartCancel() override;
    void FinishDown() override;
    void FinishCancel() override;
    void BuildStateAnim(const nn::ui2d::ControlSrc& src, LayoutEx* layout) override;

private:
    /* 0x78 */ AnimatorSet* mFirstTouchAnims = nullptr;
    /* 0x80 */ AnimatorSet* mSecondTouchAnims = nullptr;
    /* 0x88 */ bool mIsSelected = false;
};
static_assert(sizeof(TwoTouchCheckKeepButton) == 0x90);

}  // namespace eui
