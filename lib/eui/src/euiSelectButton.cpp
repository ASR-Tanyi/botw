#include "eui/euiSelectButton.h"
#include <iterator>
#include <nn/ui2d/ui2d_ControlSrc.h>
#include "eui/euiAnimator.h"
#include "eui/euiAnimatorSet.h"
#include "eui/euiLayoutEx.h"

namespace eui {

const char* SelectButton::getClassName() const {
    return "SelectButton";
}

SelectButton::SelectButton(const SelectButton& other, LayoutEx* layout, sead::Heap* heap) {
    CloneImpl_(other, layout, heap);
}

void SelectButton::BuildStateAnim(const nn::ui2d::ControlSrc& src, LayoutEx* layout) {
    const char* const anims[] = {
        src.FindFunctionalAnimName("On"),     src.FindFunctionalAnimName("TouchOn"),
        src.FindFunctionalAnimName("Off"),    src.FindFunctionalAnimName("TouchOff"),
        src.FindFunctionalAnimName("Decide"), src.FindFunctionalAnimName("TouchDecide"),
        src.FindFunctionalAnimName("Cancel"),
    };
    mStateAnims = layout->createAnimatorSet(anims, std::size(anims), true);
}

bool SelectButton::HitTest(const sead::Vector2f& pos) const {
    if (mState == State_Cancel)
        return false;
    return AnimButton::HitTest(pos);
}

bool SelectButton::ProcessOn() {
    switch (mState) {
    case State_OffIdle:
    case State_Off:
        StartOn();
        ChangeState(State_On);
        return true;
    case State_On:
    case State_OnIdle:
    case State_DownIdle:
        return true;
    case State_Down:
    case State_Cancel:
        return false;
    }
    return true;
}

bool SelectButton::ProcessOff() {
    switch (mState) {
    case State_On:
        StartOff();
        ChangeState(State_Off);
        return true;
    case State_OnIdle:
        StartOff();
        ChangeState(State_Off);
        return true;
    default:
        return true;
    }
}

void SelectButton::StartCancel() {
    mStateAnims->select(StateAnim_Cancel)->Play(Animator::PlayType_OneShot, 1.0f);
}

bool SelectButton::UpdateCancel() {
    return mStateAnims->getCurrent()->IsFinished();
}

bool SelectButton::ProcessCancel() {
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

void SelectButton::FinishDown() {
    ChangeState(State_DownIdle);
}

void SelectButton::FinishCancel() {
    SelectStateAnim(StateAnim_On)->StopAtMin();
    ChangeState(State_OffIdle);
}

}  // namespace eui
