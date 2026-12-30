#include "eui/euiDragButton.h"
#include <iterator>
#include <nn/ui2d/ui2d_ControlSrc.h>
#include <nn/ui2d/ui2d_Pane.h>
#include "eui/euiAnimator.h"
#include "eui/euiLayoutEx.h"

namespace eui {

const char* DragButton::getClassName() const {
    return "DragButton";
}

DragButton::DragButton() {
    mFlags.set(Flag_Draggable);
}

void DragButton::Build(const nn::ui2d::ControlSrc& src, LayoutEx* layout) {
    AnimButton::Build(src, layout);
    mFlags.reset(Flag_IsPartsButton);
    mDragPane = layout->GetRootPane();
}

void DragButton::StartDrag(const sead::Vector2f& pos) {
    mDragStartPos.x = pos.x;
    mDragStartPos.y = pos.y;
    mPaneStartPos.set(mDragPane->GetTranslate().x, mDragPane->GetTranslate().y);
}

void DragButton::UpdateDrag(const sead::Vector2f* pos) {
    if (!pos)
        return;

    f32 x = mPaneStartPos.x;
    if (mCanMoveX)
        x += pos->x - mDragStartPos.x;
    f32 y = mPaneStartPos.y;
    if (mCanMoveY)
        y += pos->y - mDragStartPos.y;
    mDragPane->SetTranslate(x, y);
}

void DragButton::FinishDrag(const sead::Vector2f* pos) {
    if (mFlags.isOn(Flag_Touch))
        Off();
    else
        Cancel();
}

void DragButton::BuildStateAnim(const nn::ui2d::ControlSrc& src, LayoutEx* layout) {
    const char* const anims[] = {
        src.FindFunctionalAnimName("On"),     src.FindFunctionalAnimName("TouchOn"),
        src.FindFunctionalAnimName("Off"),    src.FindFunctionalAnimName("TouchOff"),
        src.FindFunctionalAnimName("Decide"), src.FindFunctionalAnimName("TouchDecide"),
        src.FindFunctionalAnimName("Cancel"), src.FindFunctionalAnimName("TouchCancel"),
    };
    mStateAnims = layout->createAnimatorSet(anims, std::size(anims), true);
}

void DragButton::StartCancel() {
    SelectStateAnim(StateAnim_Cancel)->Play(Animator::PlayType_OneShot, 1.0f);
}

void DragButton::FinishCancel() {
    if (mFlags.isOn(Flag_Touch)) {
        SelectStateAnim(StateAnim_On)->StopAtMin();
        ChangeState(State_OffIdle);
    } else {
        SelectStateAnim(StateAnim_On)->StopAtMax();
        ChangeState(State_OnIdle);
    }
}

}  // namespace eui
