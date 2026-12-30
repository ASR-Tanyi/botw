#include "eui/euiUniteButton.h"
#include <iterator>
#include <nn/ui2d/ui2d_ControlSrc.h>
#include <nn/ui2d/ui2d_Pane.h>
#include <nn/ui2d/ui2d_ResExtUserData.h>
#include "eui/euiAnimator.h"
#include "eui/euiAnimatorSet.h"
#include "eui/euiLayoutEx.h"

namespace eui {

const char* UniteButton::getClassName() const {
    return "UniteButton";
}

UniteButton::UniteButton() = default;

UniteButton::UniteButton(const UniteButton& other, LayoutEx* layout, sead::Heap* heap)
    : mDragStartPos(other.mDragStartPos), mPaneStartPos(other.mPaneStartPos),
      mCanMoveX(other.mCanMoveX), mCanMoveY(other.mCanMoveY) {
    CloneImpl_(other, layout, heap);
    SetButtonType(other.GetButtonType());

    if (other.mCheckAnim) {
        mCheckAnim = layout->tryCreateAnimatorAutoWithWarning(other.mCheckAnim->GetTagName(), true);
        if (mCheckAnim) {
            mCheckAnim->SetSkipFirstFrame(true);
            mCheckAnim->SetSoundLink(false);
        }
    }

    if (other.mDragAnim) {
        mDragAnim = layout->tryCreateAnimatorAutoWithWarning(other.mDragAnim->GetTagName(), true);
        if (mDragAnim) {
            mDragAnim->SetSkipFirstFrame(true);
            mDragAnim->SetSoundLink(false);
        }
    }
}

void UniteButton::SetButtonType(ButtonType type) {
    mType = type;
    mFlags.change(Flag_ExcludesDown, type == ButtonType::DecisionButton);
    mFlags.change(Flag_Draggable, type == ButtonType::DragButton);
}

void UniteButton::Build(const nn::ui2d::ControlSrc& src, LayoutEx* layout) {
    AnimButton::Build(src, layout);

    const auto* type_data = layout->GetRootPane()->FindExtUserDataByName("UniteButtonType");
    if (!type_data)
        type_data = src.FindExtUserDataByName("UniteButtonType");
    if (type_data) {
        const sead::SafeString type_name = type_data->GetString();
        for (const auto type : ButtonType()) {
            if (type_name == type.text()) {
                SetButtonType(type);
                break;
            }
        }
    }

    const char* check_anim = src.FindFunctionalAnimName("Check");
    if (check_anim && *check_anim) {
        mCheckAnim = layout->tryCreateAnimatorAutoWithWarning(check_anim, true);
        if (mCheckAnim) {
            mCheckAnim->SetSkipFirstFrame(true);
            mCheckAnim->SetSoundLink(false);
        }
    }

    const char* drag_anim = src.FindFunctionalAnimName("DragOnOff");
    if (drag_anim && *drag_anim) {
        mDragAnim = layout->tryCreateAnimatorAutoWithWarning(drag_anim, true);
        if (mDragAnim) {
            mDragAnim->SetSkipFirstFrame(true);
            mDragAnim->SetSoundLink(false);
        }
    }
}

void UniteButton::Uncheck() {
    if (IsCheckable() && mIsChecked && !IsPlayDisableAnim()) {
        if (mCheckAnim)
            mCheckAnim->Play(Animator::PlayType_OneShot, -1.0f);
        mIsChecked = false;
    }
}

void UniteButton::ForceSetChecked(bool checked) {
    mIsChecked = checked;
    if (mCheckAnim) {
        if (checked)
            mCheckAnim->StopAtMax();
        else
            mCheckAnim->StopAtMin();
    }
}

void UniteButton::StartDrag(const sead::Vector2f& pos) {
    auto* pane = mLayout->GetRootPane();
    mDragStartPos.x = pos.x;
    mDragStartPos.y = pos.y;
    mPaneStartPos.set(pane->GetTranslate().x, pane->GetTranslate().y);
    if (mDragAnim)
        mDragAnim->Play(Animator::PlayType_OneShot, 1.0f);
}

void UniteButton::UpdateDrag(const sead::Vector2f* pos) {
    if (!pos)
        return;

    f32 x = mPaneStartPos.x;
    auto* pane = mLayout->GetRootPane();
    if (mCanMoveX)
        x += pos->x - mDragStartPos.x;
    f32 y = mPaneStartPos.y;
    if (mCanMoveY)
        y += pos->y - mDragStartPos.y;
    pane->SetTranslate(x, y);
}

void UniteButton::FinishDrag(const sead::Vector2f* pos) {
    if (mFlags.isOn(Flag_Touch))
        Off();
    else
        Cancel();
    if (mDragAnim)
        mDragAnim->PlayFromCurrent(Animator::PlayType_OneShot, -1.0f);
}

bool UniteButton::HitTest(const sead::Vector2f& pos) const {
    if (IsCancelable() && mState == State_Cancel)
        return false;
    return AnimButton::HitTest(pos);
}

void UniteButton::BuildStateAnim(const nn::ui2d::ControlSrc& src, LayoutEx* layout) {
    const char* const anims[] = {
        src.FindFunctionalAnimName("Select"),   src.FindFunctionalAnimName("TouchSelect"),
        src.FindFunctionalAnimName("UnSelect"), src.FindFunctionalAnimName("TouchUnSelect"),
        src.FindFunctionalAnimName("Decide"),   src.FindFunctionalAnimName("TouchDecide"),
        src.FindFunctionalAnimName("Cancel"),   src.FindFunctionalAnimName("TouchCancel"),
    };
    mStateAnims = layout->createAnimatorSet(anims, std::size(anims), true);
}

void UniteButton::StartOn() {
    AnimButton::StartOn();
}

void UniteButton::StartDown() {
    AnimButton::StartDown();

    if (mType == ButtonType::CheckButton || (mType == ButtonType::CheckKeepButton && !mIsChecked)) {
        if (!IsPlayDisableAnim()) {
            if (mCheckAnim)
                mCheckAnim->Play(Animator::PlayType_OneShot, mIsChecked ? -1.0f : 1.0f);
            mIsChecked ^= true;
        }
    }
}

bool UniteButton::UpdateDown() {
    bool finished = AnimButton::UpdateDown();
    if (IsCheckable()) {
        if (mIsChecked)
            finished = finished && mCheckAnim->IsFrameMax();
        else
            finished = finished && mCheckAnim->IsFrameMin();
    }
    return finished;
}

void UniteButton::FinishDown() {
    if (IsCancelable())
        ChangeState(State_DownIdle);
    else if (mType == ButtonType::DecisionButton)
        ChangeState(State_DownIdle);
    else
        AnimButton::FinishDown();
}

inline bool UniteButton::HasCancelAnim() const {
    return mStateAnims->getAnimator(StateAnim_Cancel) ||
           mStateAnims->getAnimator(StateAnim_TouchCancel);
}

void UniteButton::StartCancel() {
    if (IsCancelable()) {
        if (HasCancelAnim())
            SelectStateAnim(StateAnim_Cancel)->Play(Animator::PlayType_OneShot, 1.0f);
    } else {
        AnimButton::StartCancel();
    }
}

bool UniteButton::UpdateCancel() {
    if (IsCancelable()) {
        if (HasCancelAnim())
            return mStateAnims->getCurrent()->IsFinished();
        return true;
    }
    return AnimButton::UpdateCancel();
}

void UniteButton::FinishCancel() {
    if (IsCancelable()) {
        SelectStateAnim(StateAnim_On)->StopAtMin();
        ChangeState(State_OffIdle);
    } else {
        AnimButton::FinishCancel();
    }
}

bool UniteButton::ProcessOn() {
    switch (mType) {
    case ButtonType::DecisionButton:
        if (mState == State_Down || mState == State_DownIdle)
            return true;
        break;
    case ButtonType::DragButton:
    case ButtonType::SelectButton:
        if (mState == State_DownIdle)
            return true;
        break;
    default:
        break;
    }
    return AnimButton::ProcessOn();
}

bool UniteButton::ProcessOff() {
    switch (mType) {
    case ButtonType::DecisionButton:
    case ButtonType::DragButton:
    case ButtonType::SelectButton:
        if (mState == State_Down || mState == State_DownIdle)
            return true;
        break;
    default:
        break;
    }
    return AnimButton::ProcessOff();
}

bool UniteButton::ProcessCancel() {
    if (!IsCancelable())
        return true;

    switch (mState) {
    case State_OffIdle:
    case State_On:
    case State_Off:
    case State_OnIdle:
        return true;
    case State_Down:
        return false;
    case State_DownIdle:
        StartCancel();
        ChangeState(State_Cancel);
        return true;
    case State_Cancel:
        return true;
    }
    return true;
}

}  // namespace eui
