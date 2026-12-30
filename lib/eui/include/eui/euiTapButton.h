#pragma once

#include "eui/euiAnimButton.h"

namespace eui {

class ButtonGroup;

/// A bounding pane that plays an animation when it is touched.
class TapButton : public AnimButton {
public:
    const char* getClassName() const override;
    NN_RUNTIME_TYPEINFO(AnimButton)

    TapButton() = default;
    ~TapButton() override = default;

    /// Creates a button if the pane has "TapButtonAnim" user data.
    static void CreateTapButton(nn::ui2d::Pane* pane, LayoutEx* layout, ButtonGroup* group);

    void Initialize(sead::Heap* heap, nn::ui2d::Pane* pane, Animator* animator, LayoutEx* layout);
    void On() override;
    void Off() override;
    void ForceOff() override;

protected:
    bool ProcessDown() override;
    void FinishDown() override;
};

}  // namespace eui
