#include "eui/euiHoverButton.h"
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

const char* HoverButton::getClassName() const {
    return "HoverButton";
}

void HoverButton::CreateHoverButton(nn::ui2d::Pane* pane, LayoutEx* layout, ButtonGroup* group) {
    if (!nn::font::IsDerivedFrom<BoundingEx>(pane))
        return;

    const auto* data = pane->FindExtUserDataByName("HoverButtonAnim");
    if (!data)
        return;

    auto* animator = layout->tryCreateAnimatorAuto(data->GetString(), true);
    if (!animator)
        return;

    auto* heap = GetNwAllocatorHeap();
    auto* button = new (heap) HoverButton;
    button->Initialize(heap, pane, animator, layout);
    group->GetButtonList().push_back(*button);
}

void HoverButton::Initialize(sead::Heap* heap, nn::ui2d::Pane* pane, Animator* animator,
                             LayoutEx* layout) {
    mLayout = layout;
    SetTouch(layout->getScreen() && layout->getScreen()->isTouchDevice());
    mFlags.reset(Flag_IsPartsButton);
    mHitPane = pane;
    mStateAnims = new (heap) AnimatorSet;
    mStateAnims->allocBuffer(4, heap);
    animator->SetSoundLink(false);
    animator->SetSkipFirstFrame(true);
    mStateAnims->setAnimator(StateAnim_On, animator);
    mName = pane->GetName();
    mFlags.set(Flag_NoTrigTouchOn);
}

void HoverButton::Down() {
    if (IsTouch())
        Off();
}

}  // namespace eui
