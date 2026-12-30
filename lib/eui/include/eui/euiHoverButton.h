#pragma once

#include "eui/euiAnimButton.h"

namespace eui {

class ButtonGroup;

/// A bounding pane that plays an animation while the pointer is on it.
class HoverButton : public AnimButton {
public:
    const char* getClassName() const override;
    NN_RUNTIME_TYPEINFO(AnimButton)

    HoverButton() = default;
    ~HoverButton() override = default;

    /// Creates a button if the pane has "HoverButtonAnim" user data.
    static void CreateHoverButton(nn::ui2d::Pane* pane, LayoutEx* layout, ButtonGroup* group);

    void Initialize(sead::Heap* heap, nn::ui2d::Pane* pane, Animator* animator, LayoutEx* layout);
    void Down() override;
};

}  // namespace eui
