#include "eui/euiCheckButton.h"
#include <nn/ui2d/ui2d_ControlSrc.h>
#include "eui/euiAnimator.h"
#include "eui/euiLayoutEx.h"

namespace eui {

const char* CheckButton::getClassName() const {
    return "CheckButton";
}

CheckButton::CheckButton(const CheckButton& other, LayoutEx* layout, sead::Heap* heap)
    : mIsChecked(other.mIsChecked) {
    CloneImpl_(other, layout, heap);
    mCheckAnim = layout->tryCreateAnimatorAutoWithWarning(other.mCheckAnim->GetTagName(), true);
    mCheckAnim->SetSkipFirstFrame(true);
    mCheckAnim->SetSoundLink(false);
}

void CheckButton::Build(const nn::ui2d::ControlSrc& src, LayoutEx* layout) {
    AnimButton::Build(src, layout);

    mCheckAnim =
        layout->tryCreateAnimatorAutoWithWarning(src.FindFunctionalAnimName("Check"), true);
    mCheckAnim->SetSkipFirstFrame(true);
    mCheckAnim->SetSoundLink(false);
}

void CheckButton::StartDown() {
    AnimButton::StartDown();

    if (mIsCheckEnabled && !IsPlayDisableAnim()) {
        if (mCheckAnim)
            mCheckAnim->Play(Animator::PlayType_OneShot, mIsChecked ? -1.0f : 1.0f);
        mIsChecked ^= true;
    }
}

bool CheckButton::UpdateDown() {
    bool finished = AnimButton::UpdateDown();
    if (mIsCheckEnabled && mCheckAnim && !IsPlayDisableAnim()) {
        if (mIsChecked)
            finished = finished && mCheckAnim->IsFrameMax();
        else
            finished = finished && mCheckAnim->IsFrameMin();
    }
    return finished;
}

}  // namespace eui
