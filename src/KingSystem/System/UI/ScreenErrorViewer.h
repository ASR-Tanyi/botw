#pragma once

#include <container/seadBuffer.h>
#include "KingSystem/System/UI/ScreenBaseEx.h"

namespace eui {
class UniteButton;
}

namespace ksys::ui {

/// Shows an error and closes the game or asks the player what to do.
class ScreenErrorViewer : public ScreenBaseEx {
    SEAD_RTTI_OVERRIDE(ScreenErrorViewer, ScreenBaseEx)
public:
    ScreenErrorViewer();

    enum class ButtonNum {
        None = 0,
        One = 1,
        Two = 2,
    };

    /// Error codes that are not in the range of the error messages are ignored.
    void setErrorCode(s32 code);
    ButtonNum getButtonNum() const { return mButtonNum; }

    bool isEnableControl() const override { return true; }

    /// Describes the message of an error.
    struct ErrorInfo {
        s32 code;
        /// 0, 1 (the title is shown) or the code of the error whose message is used.
        s32 type;
        /// The label of the text of the button. There are two buttons if this is >= 200.
        s32 button;
    };

protected:
    const char* getLayoutName_() const override { return "ErrorViewer_00"; }
    void onInitialize_(sead::Heap* heap) override;
    void onUpdate_() override;
    void onOpenStart_() override;
    void onOpenEnd_() override;
    void onCloseEnd_() override;
    void onButtonDownStart_(eui::AnimButton* button) override;
    void onButtonDownEnd_(eui::AnimButton* button) override;

private:
    /* 0x300 */ sead::Buffer<const ErrorInfo> mErrors;
    /* 0x310 */ s32 mErrorCode = -1;
    /* 0x314 */ ButtonNum mButtonNum = ButtonNum::None;
    /* 0x318 */ f32 mTextBoxY = 0.0;
    /* 0x31c */ bool mIsScrollable = false;
    /* 0x31d */ bool mIsLeftButtonPressed = false;
    /* 0x320 */ eui::Animator* mButtonAnimator = nullptr;
    /* 0x328 */ eui::Animator* mScrollBarAnimator = nullptr;
    /* 0x330 */ eui::Animator* mTitleAnimator = nullptr;
    /* 0x338 */ eui::Animator* mMaskAnimator = nullptr;
    /* 0x340 */ eui::UniteButton* mButton = nullptr;
    /* 0x348 */ eui::UniteButton* mLeftButton = nullptr;
    /* 0x350 */ eui::UniteButton* mRightButton = nullptr;
    /* 0x358 */ nn::ui2d::Pane* mSlideButtonPane = nullptr;
    /* 0x360 */ f32 mSlideStartY = 0.0;
    /* 0x364 */ f32 mSlideEndY = 0.0;
    /* 0x368 */ f32 mTextHeight = 0.0;
};
static_assert(sizeof(ScreenErrorViewer) == 0x370);

/// Sorted by error code.
extern const ScreenErrorViewer::ErrorInfo cErrorInfo[256];

}  // namespace ksys::ui
