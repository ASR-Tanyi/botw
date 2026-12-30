#include "eui/euiTwoTouchCheckKeepButton.h"
#include <iterator>
#include <nn/ui2d/ui2d_ControlSrc.h>
#include "eui/euiAnimator.h"
#include "eui/euiAnimatorSet.h"
#include "eui/euiLayoutEx.h"

namespace eui {

const char* TwoTouchCheckKeepButton::getClassName() const {
    return "TwoTouchCheckKeepButton";
}

TwoTouchCheckKeepButton::TwoTouchCheckKeepButton() = default;

TwoTouchCheckKeepButton::TwoTouchCheckKeepButton(const TwoTouchCheckKeepButton& other,
                                                 LayoutEx* layout, sead::Heap* heap)
    : CheckKeepButton(other, layout, heap) {
    mSecondTouchAnims = new (heap) AnimatorSet(*other.mSecondTouchAnims, layout, heap);
    mSecondTouchAnims->SetSkipFirstFrameAll(true);
    mSecondTouchAnims->SetSoundLinkAll(false);
    mSecondTouchAnims->getCurrent()->Disable();
    mFirstTouchAnims = mStateAnims;
}

bool TwoTouchCheckKeepButton::HitTest(const sead::Vector2f& pos) const {
    if (mState == State_Cancel)
        return false;
    return AnimButton::HitTest(pos);
}

void TwoTouchCheckKeepButton::ActivateByBoxCursor() {
    if (mFlags.isOn(Flag_Touch)) {
        mStateAnims = mFirstTouchAnims;
        mIsSelected = false;
    }
    AnimButton::ActivateByBoxCursor();
}

void TwoTouchCheckKeepButton::InactivateByBoxCursor() {
    AnimButton::InactivateByBoxCursor();
    if (mFlags.isOn(Flag_Touch) && mIsChecked && mState == State_Down)
        ForceOff();
}

void TwoTouchCheckKeepButton::BuildStateAnim(const nn::ui2d::ControlSrc& src, LayoutEx* layout) {
    AnimButton::BuildStateAnim(src, layout);

    const char* const anims[] = {
        src.FindFunctionalAnimName("TouchOn2"),     src.FindFunctionalAnimName(""),
        src.FindFunctionalAnimName("TouchOff2"),    src.FindFunctionalAnimName(""),
        src.FindFunctionalAnimName("TouchDecide2"), src.FindFunctionalAnimName(""),
        src.FindFunctionalAnimName("TouchCancel"),  src.FindFunctionalAnimName(""),
    };
    mSecondTouchAnims = layout->createAnimatorSet(anims, std::size(anims), true);
    mSecondTouchAnims->SetSkipFirstFrameAll(true);
    mSecondTouchAnims->SetSoundLinkAll(false);
    mSecondTouchAnims->getCurrent()->Disable();
    mFirstTouchAnims = mStateAnims;
}

bool TwoTouchCheckKeepButton::ProcessCancel() {
    if (!mFlags.isOn(Flag_Touch) || !mIsSelected)
        return AnimButton::ProcessCancel();

    switch (mState) {
    case State_OffIdle:
        StartCancel();
        ChangeState(State_Cancel);
        return true;
    case State_On:
    case State_Off:
    case State_OnIdle:
    case State_Down:
    case State_DownIdle:
        return false;
    case State_Cancel:
        return true;
    }
    return true;
}

void TwoTouchCheckKeepButton::StartDown() {
    if (mFlags.isOn(Flag_Touch) && !mIsSelected)
        AnimButton::StartDown();
    else
        CheckKeepButton::StartDown();
}

bool TwoTouchCheckKeepButton::UpdateDown() {
    if (mFlags.isOn(Flag_Touch) && !mIsSelected)
        return AnimButton::UpdateDown();
    return CheckKeepButton::UpdateDown();
}

void TwoTouchCheckKeepButton::FinishDown() {
    if (mFlags.isOn(Flag_Touch) && !mIsSelected) {
        mStateAnims = mSecondTouchAnims;
        mIsSelected = true;
    }
    AnimButton::FinishDown();
}

void TwoTouchCheckKeepButton::StartCancel() {
    mStateAnims->select(StateAnim_Cancel)->Play(Animator::PlayType_OneShot, 1.0f);
}

bool TwoTouchCheckKeepButton::UpdateCancel() {
    return mStateAnims->getCurrent()->IsFinished();
}

void TwoTouchCheckKeepButton::FinishCancel() {
    mIsSelected = false;
    mStateAnims = mFirstTouchAnims;
    SelectStateAnim(StateAnim_On)->StopAtMin();
    ChangeState(State_OffIdle);
}

}  // namespace eui
