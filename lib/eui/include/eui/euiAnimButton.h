#pragma once

#include <math/seadVector.h>
#include "eui/euiButtonBase.h"

namespace nn::ui2d {
class ControlSrc;
class Pane;
}  // namespace nn::ui2d

namespace sead {
class Heap;
}

namespace eui {

class Animator;
class AnimatorSet;

/// A button that plays an animation when its state changes.
class AnimButton : public ButtonBase {
public:
    /// Each animation is followed by its touch version.
    enum StateAnim {
        StateAnim_On = 0,
        StateAnim_TouchOn = 1,
        StateAnim_Off = 2,
        StateAnim_TouchOff = 3,
        StateAnim_Down = 4,
        StateAnim_TouchDown = 5,
        StateAnim_Cancel = 6,
        StateAnim_TouchCancel = 7,
    };

    const char* getClassName() const override;
    NN_RUNTIME_TYPEINFO(ButtonBase)

    AnimButton();
    ~AnimButton() override = default;

    void Down() override;
    void ForceOff() override;
    void ForceOn() override;
    void ForceDown() override;

protected:
    bool ProcessOn() override;
    bool ProcessOff() override;
    bool ProcessCancel() override;
    bool UpdateOn() override;
    bool UpdateOff() override;
    bool UpdateDown() override;
    void StartOn() override;
    void StartOff() override;
    void StartDown() override;
    void FinishDown() override;
    void ChangeState(State state) override;
    void ForceChangeState(State state) override;

public:
    virtual void Build(const nn::ui2d::ControlSrc& src, LayoutEx* layout);
    virtual bool HitTest(const sead::Vector2f& pos) const;
    virtual void StartDrag(const sead::Vector2f& pos);
    /// @param pos  Null if the screen is not being touched.
    virtual void UpdateDrag(const sead::Vector2f* pos);
    virtual void FinishDrag(const sead::Vector2f* pos);
    virtual void PlayDisableAnim(bool disable);
    virtual void SetDisableAnimDirect(bool disable);
    virtual void ActivateByBoxCursor();
    virtual void InactivateByBoxCursor();

    void SetTouch(bool touch);
    /// Presses and releases the button.
    bool DownOff(bool touch);
    bool IsPlayDisableAnim() const;

    nn::ui2d::Pane* GetHitPane() const { return mHitPane; }
    nn::ui2d::Pane* GetCursorPane() const { return mCursorPane; }

protected:
    friend class ButtonGroup;

    virtual void BuildStateAnim(const nn::ui2d::ControlSrc& src, LayoutEx* layout);

    /// Selects an animation (or its touch version if there is one).
    Animator* SelectStateAnim(s32 idx);
    void CloneImpl_(const AnimButton& other, LayoutEx* layout, sead::Heap* heap);
    void ApplyTouchRequest(State state);

    /* 0x48 */ AnimatorSet* mStateAnims = nullptr;
    /* 0x50 */ Animator* mDisableAnim = nullptr;
    /* 0x58 */ nn::ui2d::Pane* mHitPane = nullptr;
    /* 0x60 */ nn::ui2d::Pane* mCursorPane = nullptr;
};
static_assert(sizeof(AnimButton) == 0x68);

}  // namespace eui
