#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <prim/seadRuntimeTypeInfo.h>

namespace sead {
class Heap;
}

namespace eui {

class Animator;
class LayoutEx;

/// A set of animations. Only one of them can be enabled at a time.
class AnimatorSet {
    SEAD_RTTI_BASE(AnimatorSet)
public:
    AnimatorSet();
    AnimatorSet(const AnimatorSet& other, LayoutEx* layout, sead::Heap* heap);
    virtual ~AnimatorSet();

    void allocBuffer(u32 num, sead::Heap* heap);
    void setBuffer(u32 num, Animator** buffer);
    void setAnimator(u32 idx, Animator* animator);
    /// Disables the current animator and selects another animator.
    Animator* select(u32 idx);
    void SetSkipFirstFrameAll(bool on);
    void SetSoundLinkAll(bool on);

    Animator* getAnimator(u32 idx) const { return mAnimators[idx]; }
    Animator* getCurrent() const { return mCurrent; }

private:
    sead::Buffer<Animator*> mAnimators;
    Animator* mCurrent = nullptr;
};
static_assert(sizeof(AnimatorSet) == 0x20);

}  // namespace eui
