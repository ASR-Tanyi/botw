#include "KingSystem/System/UI/ScreenLoadSaveIcon.h"
#include <eui/euiAnimator.h>
#include <eui/euiScreenMgr.h>
#include "KingSystem/System/UI/ScreenFade.h"
#include "KingSystem/System/UI/ScreenFadeDemo.h"
#include "KingSystem/System/UI/ScreenId.h"

namespace ksys::ui {

ScreenLoadSaveIcon::ScreenLoadSaveIcon() = default;

void ScreenLoadSaveIcon::setSaving(bool saving) {
    if (!mIsSaving && saving)
        mSaveTimer = 90.0;
    mIsHidden = false;
    mShowDelay = 0.0;
    mLoadDelay = 0.0;
    mIsSaving = saving;
}

void ScreenLoadSaveIcon::setLoading(bool loading) {
    if (!mIsLoading && loading) {
        mIsHidden = true;
        mShowDelay = 16.0;
        mLoadDelay = 10.0;
    }
    mIsLoading = loading;
}

void ScreenLoadSaveIcon::onInitialize_(sead::Heap* heap) {
    mIconLayout = findPartsLayout_("Pa_SaveIcon_00");
    mTypeAnimator = mIconLayout->tryCreateAnimatorAutoWithWarning("Type", true);
    mColorAnimator = mIconLayout->tryCreateAnimatorAutoWithWarning("Color", true);
}

/// @return the color of the screen that currently fades the others.
static FadeColor getFadeColor() {
    auto* fade =
        sead::DynamicCast<ScreenFade>(eui::ScreenMgr::instance()->getScreen(ScreenId_Fade));
    if (fade && !fade->isClosed())
        return fade->getColor();

    auto* fade_demo =
        sead::DynamicCast<ScreenFadeDemo>(eui::ScreenMgr::instance()->getScreen(ScreenId_FadeDemo));
    if (fade_demo && !fade_demo->isClosed())
        return fade_demo->getColor();

    return FadeColor::Black;
}

void ScreenLoadSaveIcon::onUpdate_() {
    if (mIsLoading || mIsSaving || mSaveTimer > 0.0f) {
        if (mLoadDelay > sead::Mathf::epsilon()) {
            mLoadDelay -= getAnimationStep_();
            return;
        }

        mIsHidden = false;
        if (mShowDelay > sead::Mathf::epsilon()) {
            mShowDelay -= getAnimationStep_();
            return;
        }

        if (mSaveTimer > 0.0f)
            mSaveTimer -= getAnimationStep_();

        if (mIconLayout->getAnimState() == eui::LayoutEx::AnimState_Closed) {
            if (mIsSaving)
                mTypeAnimator->StopAtMax();
            else
                mTypeAnimator->StopAtMin();
        } else {
            if (mIsSaving || mSaveTimer > 0.0f)
                mTypeAnimator->PlayFromCurrent(eui::Animator::PlayType_OneShot, 1.0);
            else
                mTypeAnimator->PlayFromCurrent(eui::Animator::PlayType_OneShot, -1.0);
        }

        if (mIconLayout->getAnimState() == eui::LayoutEx::AnimState_Closing ||
            mIconLayout->getAnimState() == eui::LayoutEx::AnimState_Closed) {
            if (mColorAnimator) {
                const auto color = getFadeColor();
                mColorAnimator->Stop(color == FadeColor::Black ? 0.0 : 1.0);
            }
            mIconLayout->startAnimOpenImpl_(false, eui::LayoutEx::OpenAnim_Play, true);
        }
        return;
    }

    if (mIconLayout->getAnimState() == eui::LayoutEx::AnimState_Opening ||
        mIconLayout->getAnimState() == eui::LayoutEx::AnimState_Opened) {
        mIconLayout->startAnimCloseImpl_(false, false);
    } else if (mIconLayout->getAnimState() == eui::LayoutEx::AnimState_Closed) {
        close(CloseOption_1);
        mIsHidden = true;
    }
}

void ScreenLoadSaveIcon::onCloseEnd_() {
    mIsHidden = true;
    mIconLayout->startAnimCloseImpl_(false, true);
}

}  // namespace ksys::ui
