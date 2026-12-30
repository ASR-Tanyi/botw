#include "eui/euiControlCreator.h"
#include <cstring>
#include <nn/ui2d/ui2d_ControlSrc.h>
#include <nn/ui2d/ui2d_Layout.h>
#include "eui/euiBoxCursorControl.h"
#include "eui/euiButtonGroup.h"
#include "eui/euiCheckButton.h"
#include "eui/euiCheckKeepButton.h"
#include "eui/euiDecisionButton.h"
#include "eui/euiDragButton.h"
#include "eui/euiLayoutEx.h"
#include "eui/euiNormalButton.h"
#include "eui/euiSelectButton.h"
#include "eui/euiTraceGaugeControl.h"
#include "eui/euiTwoTouchCheckKeepButton.h"
#include "eui/euiUniteButton.h"

namespace eui {

ControlCreator::ControlCreator(ButtonGroup* button_group, ControlList* controls,
                               ControlList* letter_controls)
    : mButtonGroup(button_group), mControls(controls), mLetterControls(letter_controls) {}

void ControlCreator::CreateControl(nn::gfx::Device* device, nn::ui2d::Layout* layout,
                                   const nn::ui2d::ControlSrc& src) {
    CreateControlImpl_(src, layout);
}

ControlBase* ControlCreator::CreateControlImpl_(const nn::ui2d::ControlSrc& src,
                                                nn::ui2d::Layout* layout) {
    auto* layout_ex = static_cast<LayoutEx*>(layout);
    const char* name = src.GetControlName();
    AnimButton* button;

    if (std::strcmp("NormalButton", name) == 0) {
        button = nn::ui2d::Layout::AllocateAndConstruct<NormalButton>();
    } else if (std::strcmp("DecisionButton", name) == 0) {
        button = nn::ui2d::Layout::AllocateAndConstruct<DecisionButton>();
    } else if (std::strcmp("SelectButton", name) == 0) {
        button = nn::ui2d::Layout::AllocateAndConstruct<SelectButton>();
    } else if (std::strcmp("CheckButton", name) == 0) {
        button = nn::ui2d::Layout::AllocateAndConstruct<CheckButton>();
    } else if (std::strcmp("DragButton", name) == 0) {
        button = nn::ui2d::Layout::AllocateAndConstruct<DragButton>();
    } else if (std::strcmp("CheckKeepButton", name) == 0) {
        button = nn::ui2d::Layout::AllocateAndConstruct<CheckKeepButton>();
    } else if (std::strcmp("TwoTouchCheckKeepButton", name) == 0) {
        button = nn::ui2d::Layout::AllocateAndConstruct<TwoTouchCheckKeepButton>();
    } else if (std::strcmp("UniteButton", name) == 0) {
        button = nn::ui2d::Layout::AllocateAndConstruct<UniteButton>();
    } else {
        ControlBase* control = nullptr;
        if (std::strcmp("BoxCursor", name) == 0) {
            auto* box_cursor = nn::ui2d::Layout::AllocateAndConstruct<BoxCursorControl>();
            box_cursor->initialize(src, layout_ex);
            control = box_cursor;
        } else if (std::strcmp("TraceGauge", name) == 0) {
            auto* trace_gauge = nn::ui2d::Layout::AllocateAndConstruct<TraceGaugeControl>();
            trace_gauge->initialize(src, layout_ex);
            control = trace_gauge;
        }
        if (control)
            mControls->push_back(*control);
        return control;
    }

    button->Build(src, layout_ex);
    if (button)
        InsertButtonToButtonGroup_(button);
    return button;
}

void ControlCreator::InsertButtonToButtonGroup_(AnimButton* button) {
    auto& buttons = mButtonGroup->GetButtonList();
    if (buttons.empty()) {
        buttons.push_back(*button);
        return;
    }

    AnimButton* next = nullptr;
    AnimButton* other = &buttons.back();
    while (other) {
        if (other->GetLayout()->getParentLayout() != button->GetLayout()) {
            if (next)
                buttons.insert(buttons.iterator_to(*next), *button);
            else
                buttons.push_back(*button);
            return;
        }

        AnimButton* prev = &buttons.front() == other ? nullptr : &*--buttons.iterator_to(*other);
        next = other;
        other = prev;
    }
    buttons.push_front(*button);
}

}  // namespace eui
