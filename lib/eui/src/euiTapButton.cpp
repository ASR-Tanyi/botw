#include "eui/euiTapButton.h"
#include <nn/ui2d/ui2d_DynamicCast.h>
#include <nn/ui2d/ui2d_Pane.h>
#include <nn/ui2d/ui2d_ResExtUserData.h>
#include "eui/euiAnimator.h"
#include "eui/euiAnimatorSet.h"
#include "eui/euiBoundingEx.h"
#include "eui/euiButtonGroup.h"
#include "eui/euiLayoutEx.h"
#include "eui/euiScreen.h"
#include "eui/euiUtil.h"

namespace eui {

const char* TapButton::getClassName() const {
    return "TapButton";
}

void TapButton::CreateTapButton(nn::ui2d::Pane* pane, LayoutEx* layout, ButtonGroup* group) {
    if (!nn::font::IsDerivedFrom<BoundingEx>(pane))
        return;

    const auto* data = pane->FindExtUserDataByName("TapButtonAnim");
    if (!data)
        return;

    auto* animator = layout->tryCreateAnimatorAuto(data->GetString(), true);
    if (!animator)
        return;

    auto* heap = GetNwAllocatorHeap();
    auto* button = new (heap) TapButton;
    button->Initialize(heap, pane, animator, layout);
    group->GetButtonList().push_back(*button);
}

void TapButton::Initialize(sead::Heap* heap, nn::ui2d::Pane* pane, Animator* animator,
                           LayoutEx* layout) {
    mLayout = layout;
    SetTouch(layout->getScreen() && layout->getScreen()->isTouchDevice());
    mHitPane = pane;
    mStateAnims = new (heap) AnimatorSet;
    mStateAnims->allocBuffer(6, heap);
    animator->SetSoundLink(false);
    animator->SetSkipFirstFrame(true);
    mStateAnims->setAnimator(StateAnim_Down, animator);
    mName = pane->GetName();
    mFlags.set(Flag_DownWithTouchOn);
}

void TapButton::On() {}

void TapButton::Off() {}

bool TapButton::ProcessDown() {
    switch (mState) {
    case State_OffIdle:
        StartDown();
        ChangeState(State_Down);
        return false;
    case State_On:
        return false;
    case State_Off:
        return false;
    case State_OnIdle:
        return false;
    case State_Cancel:
        return false;
    case State_Down:
        return true;
    case State_DownIdle:
        return true;
    }
    return true;
}

void TapButton::FinishDown() {
    ChangeState(State_DownIdle);
    ChangeState(State_OffIdle);
}

void TapButton::ForceOff() {
    ButtonBase::ForceOff();
    SelectStateAnim(StateAnim_Down)->StopAtMin();
}

}  // namespace eui
