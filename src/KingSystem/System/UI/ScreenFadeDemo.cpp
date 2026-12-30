#include "KingSystem/System/UI/ScreenFadeDemo.h"
#include "KingSystem/Sound/sndSoundMgr.h"
#include "KingSystem/System/UI/UI.h"

namespace ksys::ui {

ScreenFadeDemo::ScreenFadeDemo() = default;

void ScreenFadeDemo::setColor(FadeColor color) {
    if (color != FadeColor::Black)
        mColorAnimator->StopAtMax();
    else
        mColorAnimator->StopAtMin();
}

FadeColor ScreenFadeDemo::getColor() const {
    return mColorAnimator->IsFrameMax() ? FadeColor::White : FadeColor::Black;
}

void ScreenFadeDemo::setFadeType(ScreenFade::FadeType type) {
    mFadeType = type;
    updateFadeAnimators();
}

void ScreenFadeDemo::updateFadeAnimators() {
    if (!isClosed() && !isOpened())
        return;

    if (mFadeType == ScreenFade::FadeType_Demo) {
        mInAnimators.getCurrent()->StopAtMin();
        if (isOpened())
            mInDemoAnimator->StopAtMax();
        else
            mInDemoAnimator->StopAtMin();
        mLayout->setOpenAnimator(mInDemoAnimator);
        mLayout->setCloseAnimator(nullptr);
    } else {
        mInDemoAnimator->StopAtMin();
        mInAnimators.select(mFadeType);
        mOutAnimators.select(mFadeType);
        if (isOpened())
            mInAnimators.getCurrent()->StopAtMax();
        else
            mInAnimators.getCurrent()->StopAtMin();
        mLayout->setOpenAnimator(mInAnimators.getCurrent());
        mLayout->setCloseAnimator(mOutAnimators.getCurrent());
    }
}

void ScreenFadeDemo::updateDemoFrame(f32 frame) {
    if (mDemoFadeDirection == -1 || mDemoStartFrame == 0.0f)
        closeForDemo();

    const f32 demo_length = mDemoStartFrame;
    const f32 open_length = getOpenFrameSize();
    if (open_length == 0.0f)
        return;

    const f32 ratio = sead::Mathf::min(demo_length, frame) / mDemoStartFrame;
    f32 target_frame;
    if (mDemoFadeDirection == 0)
        target_frame = open_length - open_length * ratio;
    else if (mDemoFadeDirection == 1)
        target_frame = open_length * ratio;
    else
        target_frame = 0.0;
    open(OpenOption_1);
    stopOpenAtFrame(target_frame);
}

void ScreenFadeDemo::onInitialize_(sead::Heap* heap) {
    mColorAnimator = mLayout->createAnimatorAuto("Color", true);

    mInAnimators.allocBuffer(3, heap);
    mInAnimators.setAnimator(ScreenFade::FadeType_Short,
                             mLayout->createAnimatorAuto("InShort", false));
    mLayout->getOpenAnimator()->Disable();
    mInAnimators.setAnimator(ScreenFade::FadeType_Normal, mLayout->getOpenAnimator());
    mInAnimators.setAnimator(ScreenFade::FadeType_Long,
                             mLayout->createAnimatorAuto("InLong", false));

    mOutAnimators.allocBuffer(3, heap);
    mOutAnimators.setAnimator(ScreenFade::FadeType_Short,
                              mLayout->createAnimatorAuto("OutShort", false));
    mLayout->getCloseAnimator()->Disable();
    mOutAnimators.setAnimator(ScreenFade::FadeType_Normal, mLayout->getCloseAnimator());
    mOutAnimators.setAnimator(ScreenFade::FadeType_Long,
                              mLayout->createAnimatorAuto("OutLong", false));

    mInDemoAnimator = mLayout->createAnimatorAuto("InDemo", true);
    mInDemoAnimator->StopAtMin();
    updateFadeAnimators();
}

void ScreenFadeDemo::onUpdate_() {}

void ScreenFadeDemo::onOpenStart_() {
    mIsOpenEnd = false;
    snd::SoundMgr::instance()->fadeOut(
        ScreenFade::getSoundFadeType(
            false, mLayout->getAnimState() == eui::LayoutEx::AnimState_Opened, mFadeType),
        snd::SoundMgr::FadeSource::FadeDemo);
    UI::instance()->sub_71010A7994(true);
}

void ScreenFadeDemo::onOpenEnd_() {}

void ScreenFadeDemo::onCloseStart_() {
    snd::SoundMgr::instance()->fadeIn(
        ScreenFade::getSoundFadeType(
            false, mLayout->getAnimState() == eui::LayoutEx::AnimState_Closed, mFadeType),
        snd::SoundMgr::FadeSource::FadeDemo);
    UI::instance()->sub_71010A7994(false);
}

void ScreenFadeDemo::onCloseEnd_() {
    snd::SoundMgr::instance()->sub_71011FC288();
}

bool ScreenFadeDemo::isOpenEnd_() {
    // The screen has to be drawn once before it is regarded as opened.
    if (mIsOpenEnd)
        return true;
    if (ScreenBaseEx::isOpenEnd_())
        mIsOpenEnd = true;
    return false;
}

}  // namespace ksys::ui
