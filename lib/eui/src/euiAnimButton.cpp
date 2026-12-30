#include "eui/euiAnimButton.h"
#include <math/seadMathCalcCommon.h>
#include <nn/ui2d/ui2d_ControlSrc.h>
#include <nn/ui2d/ui2d_Pane.h>
#include "eui/euiAnimator.h"
#include "eui/euiAnimatorSet.h"
#include "eui/euiBoxCursorNode.h"
#include "eui/euiButtonGroup.h"
#include "eui/euiLayoutEx.h"
#include "eui/euiScreen.h"
#include "eui/euiUtil.h"

namespace eui {

const char* AnimButton::getClassName() const {
    return "AnimButton";
}

AnimButton::AnimButton() {
    mFlags.set(Flag_IsPartsButton);
}

// NON_MATCHING: the address of mFlags is kept in a register
void AnimButton::Build(const nn::ui2d::ControlSrc& src, LayoutEx* layout) {
    mLayout = layout;
    SetTouch(layout->getScreen() && layout->getScreen()->isTouchDevice());

    BuildStateAnim(src, layout);
    mStateAnims->SetSkipFirstFrameAll(true);
    mStateAnims->SetSoundLinkAll(false);

    const char* disable_anim = src.FindFunctionalAnimName("Disable");
    if (!disable_anim || !*disable_anim)
        disable_anim = src.FindFunctionalAnimName("Invalid");
    if (disable_anim && *disable_anim) {
        mDisableAnim = layout->tryCreateAnimatorAutoWithWarning(disable_anim, true);
        if (mDisableAnim)
            mDisableAnim->SetSoundLink(false);
    }

    const char* hit_pane = src.FindFunctionalPaneName("Hit");
    mHitPane = layout->GetRootPane()->FindPaneByName(hit_pane, true);

    const char* cursor_pane = src.FindFunctionalPaneName("Cursor");
    if (cursor_pane && *cursor_pane &&
        !layout->GetRootPane()->FindExtUserDataByName("BoxCursorOff")) {
        mCursorPane = layout->GetRootPane()->FindPaneByName(cursor_pane, true);
        auto* heap = GetNwAllocatorHeap();
        layout->getScreen()->createBoxCursorNode(heap)->initialize(this, layout->getScreen());
    }

    mName = layout->getUniqueName();

    if (src.FindExtUserDataByName("RepeatOn"))
        mFlags.set(Flag_RepeatOn);
    if (src.FindExtUserDataByName("NoTrigTouchOn"))
        mFlags.set(Flag_NoTrigTouchOn);
    if (src.FindExtUserDataByName("DownWithTouchOn"))
        mFlags.set(Flag_DownWithTouchOn);
}

void AnimButton::SetTouch(bool touch) {
    mFlags.change(Flag_Touch, touch);
    mFlags.reset(Flag_TouchRequested);
}

void AnimButton::BuildStateAnim(const nn::ui2d::ControlSrc& src, LayoutEx* layout) {
    const char* const anims[] = {
        src.FindFunctionalAnimName("On"),     src.FindFunctionalAnimName("TouchOn"),
        src.FindFunctionalAnimName("Off"),    src.FindFunctionalAnimName("TouchOff"),
        src.FindFunctionalAnimName("Decide"), src.FindFunctionalAnimName("TouchDecide"),
    };
    mStateAnims = layout->createAnimatorSet(anims, std::size(anims), true);
}

bool AnimButton::DownOff(bool touch) {
    if (!mFlags.isOnAll(Flag_AcceptsDown | Flag_Active))
        return false;

    auto* screen = mLayout->getScreen();
    if (screen && screen->getButtonGroup()->IsExistExcludingDown())
        return false;

    if (touch && mFlags.isOn(Flag_Touch)) {
        mFlags.reset(Flag_Touch);
        mFlags.set(Flag_TouchRequested);
    }

    Down();

    if (!mFlags.isOn(Flag_SelectedByBoxCursor)) {
        if (!screen || !mCursorPane || !screen->moveBoxCursorByButton(this))
            Off();
    }
    return true;
}

void AnimButton::Down() {
    ButtonBase::Down();
    mFlags.reset(Flag_Repeated);
}

bool AnimButton::HitTest(const sead::Vector2f& pos) const {
    if (!mHitPane)
        return false;

    const auto& mtx = mHitPane->GetGlobalMatrix();
    const f32 half_width = sead::Mathf::abs(mHitPane->GetSize().width * mtx.m[0][0]) * 0.5f;
    const f32 half_height = sead::Mathf::abs(mHitPane->GetSize().height * mtx.m[1][1]) * 0.5f;
    sead::Vector2f center;
    GetPanePosition(&center, *mHitPane);

    switch (mHitPane->GetBasePositionX()) {
    case nn::ui2d::Pane::HorizontalPosition_Left:
        center.x = center.x + half_width;
        break;
    case nn::ui2d::Pane::HorizontalPosition_Right:
        center.x = center.x - half_width;
        break;
    default:
        break;
    }

    switch (mHitPane->GetBasePositionY()) {
    case nn::ui2d::Pane::VerticalPosition_Top:
        center.y = center.y - half_height;
        break;
    case nn::ui2d::Pane::VerticalPosition_Bottom:
        center.y = center.y + half_height;
        break;
    default:
        break;
    }

    if (center.x - half_width <= pos.x && pos.x <= center.x + half_width) {
        if (center.y - half_height <= pos.y)
            return pos.y <= center.y + half_height;
        return false;
    }
    return false;
}

void AnimButton::StartDrag(const sead::Vector2f& pos) {}

void AnimButton::UpdateDrag(const sead::Vector2f* pos) {}

void AnimButton::FinishDrag(const sead::Vector2f* pos) {}

void AnimButton::PlayDisableAnim(bool disable) {
    if (mDisableAnim)
        mDisableAnim->PlayFromCurrent(Animator::PlayType_OneShot, disable ? 1.0f : -1.0f);
}

void AnimButton::SetDisableAnimDirect(bool disable) {
    if (!mDisableAnim)
        return;
    if (disable)
        mDisableAnim->StopAtMax();
    else
        mDisableAnim->StopAtMin();
}

bool AnimButton::IsPlayDisableAnim() const {
    if (!mDisableAnim)
        return false;
    if (mDisableAnim->GetSpeed() > 0.0f)
        return true;
    return mDisableAnim->IsFrameMax();
}

void AnimButton::ActivateByBoxCursor() {
    SetTouch(false);
    mFlags.set(Flag_SelectedByBoxCursor);
    On();
}

void AnimButton::InactivateByBoxCursor() {
    mFlags.reset(Flag_SelectedByBoxCursor);
    Off();
    if (mLayout->getScreen()->isTouchDevice())
        mFlags.set(Flag_TouchRequested);
}

void AnimButton::ForceOff() {
    ButtonBase::ForceOff();
    SelectStateAnim(StateAnim_On)->StopAtMin();
}

Animator* AnimButton::SelectStateAnim(s32 idx) {
    s32 anim_idx = idx + 1;
    if (!mFlags.isOn(Flag_Touch) || !mStateAnims->getAnimator(anim_idx))
        anim_idx = idx;
    return mStateAnims->select(anim_idx);
}

void AnimButton::ForceOn() {
    ButtonBase::ForceOn();
    SelectStateAnim(StateAnim_On)->StopAtMax();
}

void AnimButton::ForceDown() {
    ButtonBase::ForceDown();
    SelectStateAnim(StateAnim_Down)->StopAtMax();
}

void AnimButton::StartOn() {
    const bool has_off_anim = mStateAnims->getAnimator(StateAnim_Off) != nullptr;
    auto* anim = SelectStateAnim(StateAnim_On);
    if (has_off_anim)
        anim->Play(Animator::PlayType_OneShot, 1.0f);
    else
        anim->PlayFromCurrent(Animator::PlayType_OneShot, 1.0f);
}

void AnimButton::StartOff() {
    if (mStateAnims->getAnimator(StateAnim_Off))
        SelectStateAnim(StateAnim_Off)->Play(Animator::PlayType_OneShot, 1.0f);
    else
        SelectStateAnim(StateAnim_On)->PlayFromCurrent(Animator::PlayType_OneShot, -1.0f);
}

void AnimButton::StartDown() {
    SelectStateAnim(StateAnim_Down)->Play(Animator::PlayType_OneShot, 1.0f);
}

bool AnimButton::UpdateOn() {
    return mStateAnims->getCurrent()->IsFinished();
}

bool AnimButton::UpdateOff() {
    return mStateAnims->getCurrent()->IsFinished();
}

bool AnimButton::UpdateDown() {
    return mStateAnims->getCurrent()->IsFinished();
}

bool AnimButton::ProcessOn() {
    switch (mState) {
    case State_OffIdle:
        StartOn();
        ChangeState(State_On);
        return true;
    case State_On:
        return true;
    case State_Off:
        StartOn();
        ChangeState(State_On);
        return true;
    case State_OnIdle:
        return true;
    case State_Down:
        return false;
    case State_DownIdle:
        if (mFlags.isOn(Flag_Touch)) {
            StartOn();
            ChangeState(State_On);
        }
        return true;
    case State_Cancel:
        return false;
    }
    return true;
}

bool AnimButton::ProcessOff() {
    switch (mState) {
    case State_On:
        StartOff();
        ChangeState(State_Off);
        return true;
    case State_OnIdle:
        StartOff();
        ChangeState(State_Off);
        return true;
    case State_OffIdle:
    case State_Off:
    case State_DownIdle:
    case State_Cancel:
        return true;
    case State_Down:
        return mFlags.isOn(Flag_Touch);
    }
    return true;
}

bool AnimButton::ProcessCancel() {
    return true;
}

void AnimButton::FinishDown() {
    if (mFlags.isOn(Flag_Touch)) {
        SelectStateAnim(StateAnim_On)->StopAtMin();
        ChangeState(State_DownIdle);
        ChangeState(State_OffIdle);
    } else {
        ChangeState(State_DownIdle);
        ChangeState(State_OnIdle);
    }
}

inline void AnimButton::ApplyTouchRequest(State state) {
    if ((state == State_OffIdle || state == State_Off) && mFlags.isOn(Flag_TouchRequested))
        SetTouch(true);
}

void AnimButton::ChangeState(State state) {
    if (mState == state)
        return;
    ApplyTouchRequest(state);
    if (mLayout->getScreen())
        mLayout->getScreen()->buttonStateChangeCallback(this, GetState(), state);
    mState = state;
}

void AnimButton::ForceChangeState(State state) {
    if (mState == state)
        return;
    ApplyTouchRequest(state);
    mState = state;
}

void AnimButton::CloneImpl_(const AnimButton& other, LayoutEx* layout, sead::Heap* heap) {
    mLayout = layout;
    SetTouch(other.IsTouch());

    mStateAnims = new (heap) AnimatorSet(*other.mStateAnims, layout, heap);
    mStateAnims->SetSkipFirstFrameAll(true);
    mStateAnims->SetSoundLinkAll(false);

    if (other.mDisableAnim) {
        mDisableAnim =
            layout->tryCreateAnimatorAutoWithWarning(other.mDisableAnim->GetTagName(), true);
        if (mDisableAnim)
            mDisableAnim->SetSoundLink(false);
    }

    if (other.mHitPane)
        mHitPane = layout->GetRootPane()->FindPaneByName(other.mHitPane->GetName(), true);

    if (other.mCursorPane) {
        mCursorPane = layout->GetRootPane()->FindPaneByName(other.mCursorPane->GetName(), true);
        auto* node = layout->getScreen()->createBoxCursorNode(heap);
        node->initialize(this, layout->getScreen());
    }

    mName = layout->getUniqueName();
}

}  // namespace eui
