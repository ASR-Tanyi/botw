#pragma once

#include <container/seadRingBuffer.h>
#include <eui/euiAnimatorSet.h>
#include "KingSystem/Sound/sndSoundMgr.h"
#include "KingSystem/System/UI/ScreenBaseEx.h"

namespace ksys::ui {

class TagProcessor;

enum class FadeColor {
    Black = 0,
    White = 1,
};

/// Fades the screen in and out. Tips are shown while the game is being loaded.
class ScreenFade : public ScreenBaseEx {
    SEAD_RTTI_OVERRIDE(ScreenFade, ScreenBaseEx)
public:
    ScreenFade();

    enum FadeType : s32 {
        FadeType_Long = 0,
        FadeType_Normal = 1,
        FadeType_Short = 2,
        FadeType_Demo = 3,
    };

    bool isEnableControl() const override { return true; }
    void open(OpenOption option) override;
    void close(CloseOption option) override;

    void setColor(FadeColor color);
    FadeColor getColor() const;
    void playColorAnimation(FadeColor color);
    void setFadeType(FadeType type);
    /// Selects the animations that correspond to the fade type.
    void updateFadeAnimators();
    /// @param loading  Whether the logo, the loading bar and tips are shown.
    void setLoading(bool loading);
    void clearTips();
    void addTip(const sead::SafeString& file, const sead::SafeString& label);
    static snd::SoundMgr::FadeType getSoundFadeType(bool loading, bool skip, s32 fade_type);
    void setProgress(f32 progress);

    void updateDemoFrame(f32 frame) override;

protected:
    struct Tip {
        const char* file = nullptr;
        const char* label = nullptr;
    };

    enum class TipState {
        Init = 0,
        /// A tip is shown for some time.
        Wait = 1,
        /// The player can switch to the next tip.
        WaitInput = 2,
        SwitchTip = 3,
        Stopped = 4,
        End = 5,
    };

    static constexpr s32 cNumTipsMax = 100;

    const char* getLayoutName_() const override { return "Fade_00"; }
    eui::TagProcessor* doCreateTagProcessor_(sead::Heap* heap) override;
    void doDraw_(const eui::DrawInfoEx::RenderBufferInfo* info) override;
    bool isOpenEnd_() override;
    void onInitialize_(sead::Heap* heap) override;
    void onUpdate_() override;
    void onOpenStart_() override;
    void onOpenEnd_() override;
    void onCloseStart_() override;
    void onCloseEnd_() override;

private:
    /// Shows the next tip.
    void updateTipMessage_();
    void endTips_();

    /* 0x300 */ eui::Animator* mColorAnimator = nullptr;
    /* 0x308 */ eui::AnimatorSet mInAnimators;
    /* 0x328 */ eui::AnimatorSet mOutAnimators;
    /// The animations of the button guide.
    /* 0x348 */ eui::AnimatorSet* mGuideAnimators = nullptr;
    /* 0x350 */ eui::AnimatorSet* mSwitchAnimators = nullptr;
    /* 0x358 */ eui::Animator* mLogoInAnimator = nullptr;
    /* 0x360 */ eui::Animator* mLogoOutAnimator = nullptr;
    /* 0x368 */ eui::Animator* mTipsInAnimator = nullptr;
    /* 0x370 */ eui::Animator* mTitleLogoInAnimator = nullptr;
    /* 0x378 */ eui::Animator* mTipsOutAnimator = nullptr;
    /* 0x380 */ eui::Animator* mTitleLogoOutAnimator = nullptr;
    /* 0x388 */ eui::Animator* mGaugeAnimator = nullptr;
    /* 0x390 */ TagProcessor* mTipsTagProcessor = nullptr;
    /* 0x398 */ eui::Animator* mHardModeAnimator = nullptr;
    /* 0x3a0 */ eui::Animator* mLoadBarHardModeAnimator = nullptr;
    /* 0x3a8 */ bool mIsLoading = false;
    /* 0x3ac */ FadeType mFadeType = FadeType_Normal;
    /// The progress of loading (0.0 - 1.0).
    /* 0x3b0 */ f32 mProgress = 0.0;
    /* 0x3b8 */ sead::RingBuffer<Tip> mTips;
    /* 0x3cc */ u8 mTipsBuffer[cNumTipsMax * sizeof(Tip)];
    /* 0xa10 */ s32 mNumShownTips = 0;
    /* 0xa14 */ TipState mTipState = TipState::Init;
    /* 0xa18 */ f32 mTipTimer = 0.0;
    /* 0xa1c */ f32 mTipDuration = 90.0;
    /// Whether the screen is faded in (0) or out (1) by the current demo. -1 if it is not.
    /* 0xa20 */ s32 mDemoFadeDirection = -1;
    /* 0xa24 */ bool mIsOpenEnd = false;
    /* 0xa25 */ bool mIsTipsStopRequested = false;
    /* 0xa26 */ bool mIsTipsEndRequested = false;
};
static_assert(sizeof(ScreenFade) == 0xa28);

}  // namespace ksys::ui
