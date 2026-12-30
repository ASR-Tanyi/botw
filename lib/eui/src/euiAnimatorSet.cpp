#include "eui/euiAnimatorSet.h"
#include "eui/euiAnimator.h"
#include "eui/euiLayoutEx.h"

namespace eui {

AnimatorSet::AnimatorSet() = default;

AnimatorSet::AnimatorSet(const AnimatorSet& other, LayoutEx* layout, sead::Heap* heap) {
    const u32 num = other.mAnimators.size();
    if (num == 0)
        return;

    allocBuffer(num, heap);
    for (auto it = other.mAnimators.begin(), end = other.mAnimators.end(); it != end; ++it) {
        const auto* animator = *it;
        if (!animator)
            continue;

        const bool is_current = animator == other.mCurrent;
        mAnimators[it.getIndex()] = layout->createAnimatorAuto(animator->GetTagName(), is_current);
        if (is_current)
            mCurrent = mAnimators[it.getIndex()];
    }
}

AnimatorSet::~AnimatorSet() = default;

void AnimatorSet::allocBuffer(u32 num, sead::Heap* heap) {
    mAnimators.tryAllocBuffer(num, heap);
    mAnimators.fill(nullptr);
}

void AnimatorSet::setBuffer(u32 num, Animator** buffer) {
    mAnimators.setBuffer(num, buffer);
    mAnimators.fill(nullptr);
}

void AnimatorSet::setAnimator(u32 idx, Animator* animator) {
    mAnimators[idx] = animator;
    if (!mCurrent)
        mCurrent = animator;
}

Animator* AnimatorSet::select(u32 idx) {
    auto* animator = mAnimators[idx];
    if (mCurrent != animator) {
        mCurrent->Disable();
        mCurrent = animator;
    }
    return animator;
}

void AnimatorSet::SetSkipFirstFrameAll(bool on) {
    for (auto* animator : mAnimators) {
        if (animator)
            animator->SetSkipFirstFrame(on);
    }
}

void AnimatorSet::SetSoundLinkAll(bool on) {
    for (auto* animator : mAnimators) {
        if (animator)
            animator->SetSoundLink(on);
    }
}

}  // namespace eui
