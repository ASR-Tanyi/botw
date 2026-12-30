#include "eui/euiCheckKeepButton.h"
#include "eui/euiAnimator.h"

namespace eui {

const char* CheckKeepButton::getClassName() const {
    return "CheckKeepButton";
}

CheckKeepButton::CheckKeepButton(const CheckKeepButton& other, LayoutEx* layout, sead::Heap* heap)
    : CheckButton(other, layout, heap) {}

void CheckKeepButton::Uncheck() {
    if (mIsCheckEnabled && mIsChecked && !IsPlayDisableAnim()) {
        if (mCheckAnim)
            mCheckAnim->Play(Animator::PlayType_OneShot, -1.0f);
        mIsChecked = false;
    }
}

void CheckKeepButton::StartDown() {
    AnimButton::StartDown();

    if (mIsCheckEnabled && !mIsChecked && !IsPlayDisableAnim()) {
        if (mCheckAnim)
            mCheckAnim->Play(Animator::PlayType_OneShot, 1.0f);
        mIsChecked = true;
    }
}

}  // namespace eui
