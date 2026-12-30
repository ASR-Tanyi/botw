#pragma once

#include "eui/euiSelectButton.h"

namespace eui {

/// A button that can be moved by dragging it.
class DragButton : public SelectButton {
public:
    const char* getClassName() const override;
    NN_RUNTIME_TYPEINFO(SelectButton)

    DragButton();
    ~DragButton() override = default;

    void Build(const nn::ui2d::ControlSrc& src, LayoutEx* layout) override;
    void StartDrag(const sead::Vector2f& pos) override;
    void UpdateDrag(const sead::Vector2f* pos) override;
    void FinishDrag(const sead::Vector2f* pos) override;

protected:
    void StartCancel() override;
    void FinishCancel() override;
    void BuildStateAnim(const nn::ui2d::ControlSrc& src, LayoutEx* layout) override;

private:
    /* 0x68 */ nn::ui2d::Pane* mDragPane = nullptr;
    /* 0x70 */ sead::Vector2f mDragStartPos{0, 0};
    /* 0x78 */ sead::Vector2f mPaneStartPos{0, 0};
    /* 0x80 */ bool mCanMoveX = true;
    /* 0x81 */ bool mCanMoveY = true;
};
static_assert(sizeof(DragButton) == 0x88);

}  // namespace eui
