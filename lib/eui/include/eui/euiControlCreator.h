#pragma once

#include <nn/gfx/gfx_Device.h>
#include "eui/euiControlBase.h"

namespace nn::ui2d {

class ControlSrc;
class Layout;

/// Creates the controls of a layout.
class ControlCreator {
public:
    virtual ~ControlCreator() {}
    virtual void CreateControl(gfx::Device* device, Layout* layout, const ControlSrc& src) = 0;
};

}  // namespace nn::ui2d

namespace eui {

class AnimButton;
class ButtonGroup;

class ControlCreator : public nn::ui2d::ControlCreator {
public:
    ControlCreator(ButtonGroup* button_group, ControlList* controls, ControlList* letter_controls);

    void CreateControl(nn::gfx::Device* device, nn::ui2d::Layout* layout,
                       const nn::ui2d::ControlSrc& src) override;

protected:
    virtual ControlBase* CreateControlImpl_(const nn::ui2d::ControlSrc& src,
                                            nn::ui2d::Layout* layout);
    /// Buttons of the same layout are kept together.
    virtual void InsertButtonToButtonGroup_(AnimButton* button);

private:
    ButtonGroup* mButtonGroup;
    ControlList* mControls;
    ControlList* mLetterControls;
};

}  // namespace eui
