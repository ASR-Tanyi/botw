#pragma once

#include <eui/euiAnimator.h>
#include <eui/euiAnimatorSet.h>
#include "KingSystem/System/UI/ScreenBaseEx.h"
#include "KingSystem/System/UI/ScreenFade.h"

namespace ksys::ui {

/// Fades the screen in and out during demos.
class ScreenFadeDemo : public ScreenBaseEx {
    SEAD_RTTI_OVERRIDE(ScreenFadeDemo, ScreenBaseEx)
public:
    ScreenFadeDemo();

    void setColor(FadeColor color);
    FadeColor getColor() const;
    void setFadeType(ScreenFade::FadeType type);
    /// Selects the animations that correspond to the fade type.
    void updateFadeAnimators();

    void updateDemoFrame(f32 frame) override;

protected:
    const char* getLayoutName_() const override { return "FadeDemo_00"; }
    bool isOpenEnd_() override;
    void onInitialize_(sead::Heap* heap) override;
    void onUpdate_() override;
    void onOpenStart_() override;
    void onOpenEnd_() override;
    void onCloseStart_() override;
    void onCloseEnd_() override;

private:
    /* 0x300 */ eui::Animator* mColorAnimator = nullptr;
    /* 0x308 */ eui::AnimatorSet mInAnimators;
    /* 0x328 */ eui::AnimatorSet mOutAnimators;
    /* 0x348 */ eui::Animator* mInDemoAnimator = nullptr;
    /* 0x350 */ ScreenFade::FadeType mFadeType = ScreenFade::FadeType_Normal;
    /// Whether the screen is faded in (0) or out (1) by the current demo. -1 if it is not.
    /* 0x354 */ s32 mDemoFadeDirection = -1;
    /* 0x358 */ bool mIsOpenEnd = false;
};
static_assert(sizeof(ScreenFadeDemo) == 0x360);

}  // namespace ksys::ui
