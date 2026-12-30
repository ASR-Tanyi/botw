#pragma once

#include <prim/seadEnum.h>
#include "eui/euiAnimButton.h"

namespace eui {

/// A button that can behave like any of the other buttons.
class UniteButton : public AnimButton {
public:
    SEAD_ENUM(ButtonType, CheckButton, CheckKeepButton, DecisionButton, DragButton, NormalButton, SelectButton)

    const char* getClassName() const override;
    NN_RUNTIME_TYPEINFO(AnimButton)

    UniteButton();
    UniteButton(const UniteButton& other, LayoutEx* layout, sead::Heap* heap);
    ~UniteButton() override = default;

    void SetButtonType(ButtonType type);
    /// @return a value of ButtonType.
    u8 GetButtonType() const { return mType; }
    void Uncheck();
    void ForceSetChecked(bool checked);
    bool IsChecked() const { return mIsChecked; }

    void Build(const nn::ui2d::ControlSrc& src, LayoutEx* layout) override;
    bool HitTest(const sead::Vector2f& pos) const override;
    void StartDrag(const sead::Vector2f& pos) override;
    void UpdateDrag(const sead::Vector2f* pos) override;
    void FinishDrag(const sead::Vector2f* pos) override;

protected:
    bool ProcessOn() override;
    bool ProcessOff() override;
    bool ProcessCancel() override;
    bool UpdateDown() override;
    bool UpdateCancel() override;
    void StartOn() override;
    void StartDown() override;
    void StartCancel() override;
    void FinishDown() override;
    void FinishCancel() override;
    void BuildStateAnim(const nn::ui2d::ControlSrc& src, LayoutEx* layout) override;

private:
    bool IsCheckable() const {
        switch (mType) {
        case ButtonType::CheckButton:
        case ButtonType::CheckKeepButton:
            return true;
        default:
            return false;
        }
    }
    /// @return whether the button stays pressed until it is cancelled.
    bool IsCancelable() const {
        return mType == ButtonType::SelectButton || mType == ButtonType::DragButton;
    }
    bool HasCancelAnim() const;

    /* 0x68 */ Animator* mCheckAnim = nullptr;
    /* 0x70 */ Animator* mDragAnim = nullptr;
    /* 0x78 */ sead::Vector2f mDragStartPos{0, 0};
    /* 0x80 */ sead::Vector2f mPaneStartPos{0, 0};
    /// See ButtonType.
    /* 0x88 */ u8 mType = ButtonType::NormalButton;
    /* 0x89 */ bool mIsChecked = false;
    /* 0x8a */ bool mCanMoveX = true;
    /* 0x8b */ bool mCanMoveY = true;
};
static_assert(sizeof(UniteButton) == 0x90);

}  // namespace eui
