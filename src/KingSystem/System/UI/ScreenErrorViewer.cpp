#include "KingSystem/System/UI/ScreenErrorViewer.h"
#include <eui/euiAnimator.h>
#include <eui/euiScreenMgr.h>
#include <eui/euiTextBoxEx.h>
#include <eui/euiUniteButton.h>
#include <nn/ui2d/ui2d_DynamicCast.h>
#include "KingSystem/System/UI/ScreenId.h"
#include "KingSystem/System/UI/UI.h"
#include "KingSystem/System/UIGlue.h"

namespace ksys::ui {

ScreenErrorViewer::ScreenErrorViewer() {
    mErrors.setBuffer(std::size(cErrorInfo), cErrorInfo);
}

void ScreenErrorViewer::setErrorCode(s32 code) {
    if (code >= 1000000 && code <= 9999999)
        mErrorCode = code;
}

void ScreenErrorViewer::onInitialize_(sead::Heap* heap) {
    mButtonAnimator = mLayout->tryCreateAnimatorAuto("BtnOff", true);
    mScrollBarAnimator = mLayout->tryCreateAnimatorAuto("ScrollBarOff_00", true);
    mTitleAnimator = mLayout->tryCreateAnimatorAuto("TitleOff", true);
    mMaskAnimator = mLayout->tryCreateAnimatorAuto("MaskOff", true);

    mTextBoxY = nn::ui2d::DynamicCast<eui::TextBoxEx*>(findPane_("T_TextBox"))->GetTranslate().y;

    mButton =
        nn::ui2d::DynamicCast<eui::UniteButton*>(mButtonGroup->FindButtonByName("L_BtnDialog"));
    mLeftButton =
        nn::ui2d::DynamicCast<eui::UniteButton*>(mButtonGroup->FindButtonByName("L_BtnDialogL"));
    mRightButton =
        nn::ui2d::DynamicCast<eui::UniteButton*>(mButtonGroup->FindButtonByName("L_BtnDialogR"));
    mButton->SetButtonType(eui::UniteButton::ButtonType::DecisionButton);
    mLeftButton->SetButtonType(eui::UniteButton::ButtonType::DecisionButton);
    mRightButton->SetButtonType(eui::UniteButton::ButtonType::DecisionButton);

    auto* scroll_bar = findPartsLayout_("L_BtnScrollBar_00");
    mSlideButtonPane = scroll_bar->GetRootPane()->FindPaneByName("N_SlideButton", true);
    mSlideStartY = scroll_bar->GetRootPane()->FindPaneByName("N_Start", true)->GetTranslate().y;
    mSlideEndY = scroll_bar->GetRootPane()->FindPaneByName("N_End", true)->GetTranslate().y;
}

// NON_MATCHING: regalloc
void ScreenErrorViewer::onUpdate_() {
    if (!mIsScrollable)
        return;

    const u32 mask = mUIController->getTrigMask() | mUIController->getRepeatMask();
    bool is_down;
    if (mask & 0x110000)
        is_down = false;
    else if (mask & 0x220000)
        is_down = true;
    else
        return;

    auto* text_box = nn::ui2d::DynamicCast<eui::TextBoxEx*>(findPane_("T_TextBox"));
    const auto* slide_pane = findPane_("B_Slide");
    const f32 range = mTextHeight - slide_pane->GetSize().height;
    f32 y = text_box->GetTranslate().y;
    const f32 line_height = text_box->GetFontSize().height + text_box->GetLineSpace();
    if (is_down) {
        y += line_height;
        if (y > mTextBoxY + range)
            y = mTextBoxY + range;
    } else {
        y -= line_height;
        if (y < mTextBoxY)
            y = mTextBoxY;
    }
    const f32 rate = (y - mTextBoxY) / range;
    text_box->SetTranslateY(y);

    const f32 x = mSlideButtonPane->GetTranslate().x;
    const f32 z = mSlideButtonPane->GetTranslate().z;
    const f32 slide_y = mSlideStartY - rate * (mSlideStartY - mSlideEndY);
    if (sead::Mathf::abs(mSlideButtonPane->GetTranslate().y - slide_y) > sead::Mathf::epsilon())
        invokeSoundLink2Event_("mc_MessageScroll");
    mSlideButtonPane->SetTranslate(x, slide_y, z);
}

void ScreenErrorViewer::onButtonDownStart_(eui::AnimButton* button) {
    if (mId != ScreenId_ErrorViewer)
        return;

    auto* screen = sead::DynamicCast<ScreenErrorViewer>(
        eui::ScreenMgr::instance()->getScreen(ScreenId_ErrorViewerDRC));
    if (screen && screen->mButtonNum == ButtonNum::One)
        screen->mButton->Down();
}

void ScreenErrorViewer::onButtonDownEnd_(eui::AnimButton* button) {
    if (mButtonNum == ButtonNum::Two)
        mIsLeftButtonPressed = mLeftButton == button;
    mButton->SetActive(false);
    mLeftButton->SetActive(false);
    mRightButton->SetActive(false);
    close(CloseOption_1);
}

void ScreenErrorViewer::onOpenEnd_() {
    if (mButtonNum == ButtonNum::None)
        UI::instance()->setErrorState(UI::ErrorState::OpenWithoutButton);
}

void ScreenErrorViewer::onCloseEnd_() {
    if (mId != ScreenId_ErrorViewer)
        return;

    sub_7100EDC638(false);

    UI::ErrorState state;
    switch (mButtonNum) {
    case ButtonNum::One:
        if (mErrorCode == 1550100 || mErrorCode == 1550102)
            state = UI::ErrorState::_5;
        else
            state = UI::ErrorState::Confirmed;
        break;
    case ButtonNum::Two:
        state = mIsLeftButtonPressed ? UI::ErrorState::LeftButton : UI::ErrorState::RightButton;
        break;
    default:
        state = UI::ErrorState::Closed;
        break;
    }
    UI::instance()->setErrorState(state);
}

}  // namespace ksys::ui
