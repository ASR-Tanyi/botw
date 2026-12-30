#include "KingSystem/System/UI/ScreenFade.h"
#include <devenv/seadEnvUtil.h>
#include <eui/euiAnimator.h>
#include <eui/euiMessageMgr.h>
#include <eui/euiMessageSet.h>
#include <eui/euiMessageString.h>
#include <eui/euiScreenMgr.h>
#include <eui/euiTextBoxEx.h>
#include <iterator>
#include <nn/ui2d/ui2d_DynamicCast.h>
#include <prim/seadSafeString.h>
#include "Game/AOC/aocHardModeManager.h"
#include "KingSystem/Event/evtEvent.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Framework/frmSeadController.h"
#include "KingSystem/System/UI/TagProcessor.h"
#include "KingSystem/System/UI/UI.h"
#include "KingSystem/System/UIGlue.h"

namespace ksys::ui {

namespace {

/// The tag processor for the text of tips.
class TipsTagProcessor : public TagProcessor {
public:
    using TagProcessor::TagProcessor;

protected:
    f32 getRubyBaseLinkOffset_() const override { return UI::instance()->getRubyBaseLineOffset(); }
};

}  // namespace

ScreenFade::ScreenFade() {
    mTips.setBuffer(cNumTipsMax, reinterpret_cast<Tip*>(mTipsBuffer));
}

void ScreenFade::open(OpenOption option) {
    ScreenBaseEx::open(option);
}

void ScreenFade::close(CloseOption option) {
    closeFadeStatusScreen();
    ScreenBaseEx::close(option);
}

void ScreenFade::setColor(FadeColor color) {
    if (color != FadeColor::Black)
        mColorAnimator->StopAtMax();
    else
        mColorAnimator->StopAtMin();
}

FadeColor ScreenFade::getColor() const {
    return mColorAnimator->IsFrameMax() ? FadeColor::White : FadeColor::Black;
}

void ScreenFade::playColorAnimation(FadeColor color) {
    if (color != FadeColor::Black)
        mColorAnimator->PlayFromCurrent(eui::Animator::PlayType_OneShot, 1.0);
    else
        mColorAnimator->PlayFromCurrent(eui::Animator::PlayType_OneShot, -1.0);
}

void ScreenFade::setFadeType(FadeType type) {
    mFadeType = type;
    updateFadeAnimators();
}

void ScreenFade::updateFadeAnimators() {
    if (!isClosed() && (mIsLoading || !isOpened()))
        return;

    if (mIsLoading) {
        mInAnimators.select(FadeType_Normal)->StopAtMin();
        mOutAnimators.select(FadeType_Normal)->Disable();
        mLayout->setOpenAnimator(mLogoInAnimator);
        mLayout->setCloseAnimator(mLogoOutAnimator);
        mLayout->getOpenAnimator()->DisableAndEraseFromActiveList();
        mLayout->getCloseAnimator()->DisableAndEraseFromActiveList();
    } else {
        mLogoInAnimator->StopAtMin();
        mLogoOutAnimator->Disable();
        mLayout->setOpenAnimator(mInAnimators.select(mFadeType));
        mLayout->getOpenAnimator()->DisableAndEraseFromActiveList();
        if (mFadeType == FadeType_Demo) {
            mLayout->setCloseAnimator(nullptr);
        } else {
            mLayout->setCloseAnimator(mOutAnimators.select(mFadeType));
            mLayout->getCloseAnimator()->DisableAndEraseFromActiveList();
        }
        if (isOpened())
            mLayout->getOpenAnimator()->StopAtMax();
    }
}

void ScreenFade::setLoading(bool loading) {
    mIsLoading = loading;
    updateFadeAnimators();
}

void ScreenFade::clearTips() {
    mTips.clear();
}

// NON_MATCHING: sead::RingBuffer lacks the function that is used to add an element
void ScreenFade::addTip(const sead::SafeString& file, const sead::SafeString& label) {
    if (!mTips.pushBack({}))
        return;

    Tip& tip = mTips.back();
    tip.file = file.cstr();
    tip.label = label.cstr();
}

snd::SoundMgr::FadeType ScreenFade::getSoundFadeType(bool loading, bool skip, s32 fade_type) {
    if (loading)
        return snd::SoundMgr::FadeType::_3;

    if (skip)
        return snd::SoundMgr::FadeType::_5;

    using SoundFadeType = snd::SoundMgr::FadeType;
    static const s32 sTypes[] = {SoundFadeType::_1, SoundFadeType::_2, SoundFadeType::_5,
                                 SoundFadeType::_6};
    if (u32(fade_type) < std::size(sTypes))
        return sTypes[fade_type];
    return SoundFadeType::_1;
}

void ScreenFade::updateDemoFrame(f32 frame) {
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

void ScreenFade::setProgress(f32 progress) {
    mProgress = progress;
}

void ScreenFade::onInitialize_(sead::Heap* heap) {
    mTipsTagProcessor =
        new (heap) TipsTagProcessor(mScreenMgr->getMessageMgr(), mScreenMgr->getFontMgr());
    switch (sead::EnvUtil::getRegionLanguage().value()) {
    case sead::RegionLanguageID::KRko:
    case sead::RegionLanguageID::CNzh:
    case sead::RegionLanguageID::TWzh:
        mTipsTagProcessor->setRubyEnabled(false);
        break;
    default:
        mTipsTagProcessor->setRubyEnabled(true);
        break;
    }
    nn::ui2d::DynamicCast<eui::TextBoxEx*>(findPane_("T_Tips_00"))
        ->SetTagProcessor(mTipsTagProcessor);

    mColorAnimator = mLayout->createAnimatorAuto("Color", true);

    mInAnimators.allocBuffer(4, heap);
    mInAnimators.setAnimator(FadeType_Short, mLayout->createAnimatorAuto("InShort", false));
    mLayout->getOpenAnimator()->Disable();
    mInAnimators.setAnimator(FadeType_Normal, mLayout->getOpenAnimator());
    mInAnimators.setAnimator(FadeType_Long, mLayout->createAnimatorAuto("InLong", false));
    mInAnimators.setAnimator(FadeType_Demo, mLayout->createAnimatorAuto("InDemo", false));

    mOutAnimators.allocBuffer(4, heap);
    mOutAnimators.setAnimator(FadeType_Short, mLayout->createAnimatorAuto("OutShort", false));
    mLayout->getCloseAnimator()->Disable();
    mOutAnimators.setAnimator(FadeType_Normal, mLayout->getCloseAnimator());
    mOutAnimators.setAnimator(FadeType_Long, mLayout->createAnimatorAuto("OutLong", false));
    mOutAnimators.setAnimator(FadeType_Demo, mLayout->createAnimatorAuto("InDemo", false));

    mLogoInAnimator = mLayout->createAnimatorAuto("LogoIn", false);
    mLogoOutAnimator = mLayout->createAnimatorAuto("LogoOut", false);
    mTipsInAnimator = mLayout->createAnimatorAuto("TipsIn", false);
    mTitleLogoInAnimator = mLayout->createAnimatorAuto("TitleLogoIn", true);
    mTipsOutAnimator = mLayout->createAnimatorAuto("TipsOut", false);
    mTitleLogoOutAnimator = mLayout->createAnimatorAuto("TitleLogoOut", false);
    mGaugeAnimator = findPartsLayout_("Pa_LoadBar_00")->createAnimatorAuto("Gauge", true);
    updateFadeAnimators();

    {
        const char* tag_names[] = {"GuideIn", "GuideOut"};
        mGuideAnimators = mLayout->createAnimatorSet(tag_names, std::size(tag_names), true);
        mGuideAnimators->select(0)->Stop(0.0);
    }
    {
        const char* tag_names[] = {"NowTipsOut", "NewTipsIn"};
        mSwitchAnimators = mLayout->createAnimatorSet(tag_names, std::size(tag_names), true);
        mSwitchAnimators->select(0)->Stop(0.0);
    }

    mHardModeAnimator = mLayout->tryCreateAnimatorAuto("HardMode", true);
    if (mHardModeAnimator)
        mHardModeAnimator->Stop(0.0);
    mLoadBarHardModeAnimator =
        findPartsLayout_("Pa_LoadBar_00")->tryCreateAnimatorAuto("HardMode", true);
    if (mLoadBarHardModeAnimator)
        mLoadBarHardModeAnimator->Stop(0.0);

    if (const auto* messages =
            eui::MessageMgr::instance()->getMessageSet("LayoutMsg/SystemWindow_01")) {
        const auto message = messages->tryFindMessage("T_DummyText_00");
        if (message.getText())
            mLayout->setMessageStringForEachId("T_DummyText_00", message, true, nullptr);
    }
    mLayout->setMessageStringForEachId(
        "T_TipsTitle_00", eui::MessageString(0, sead::WSafeString::cEmptyString.cstr()), true,
        nullptr);
    mLayout->setMessageStringForEachId(
        "T_Tips_00", eui::MessageString(0, sead::WSafeString::cEmptyString.cstr()), true, nullptr);

    findPartsLayout_("Pa_GuideA_00")->startAnimOpenImpl_(false, eui::LayoutEx::OpenAnim_Skip, true);
}

inline void ScreenFade::endTips_() {
    if (!mTipsInAnimator->IsFrameMin())
        mTipsOutAnimator->PlayAuto(1.0);
    mTitleLogoOutAnimator->PlayAuto(1.0);
    mTipState = TipState::End;
}

// NON_MATCHING: regalloc and scheduling (the name of the event)
void ScreenFade::onUpdate_() {
    const auto* event = evt::Manager::instance()->getActiveEvent();
    if (event && mDrawUnitId == 1 && event->getEventName() == "Demo169_0")
        setDrawUnitId_(0);

    if (!mIsLoading)
        return;

    if (mGaugeAnimator) {
        mGaugeAnimator->Stop(sead::Mathf::clamp(mProgress, 0.0f, 1.0f) *
                             mGaugeAnimator->GetFrameMax());
    }

    switch (mTipState) {
    case TipState::Init:
        if (mIsTipsEndRequested) {
            endTips_();
        } else if (mIsTipsStopRequested) {
            mTipState = TipState::Stopped;
        } else if (!mTips.empty() && isOpened()) {
            mTipsInAnimator->PlayAuto(1.0);
            updateTipMessage_();
            ++mNumShownTips;
            mTipState = TipState::Wait;
        }
        break;

    case TipState::Wait:
        if (mIsTipsEndRequested) {
            endTips_();
        } else if (mIsTipsStopRequested) {
            mTipState = TipState::Stopped;
        } else if (mTipTimer >= mTipDuration) {
            mGuideAnimators->select(0)->PlayAuto(1.0);
            mTipState = TipState::WaitInput;
        } else {
            mTipTimer += getAnimationStep_();
        }
        break;

    case TipState::WaitInput:
        if (mIsTipsEndRequested) {
            mGuideAnimators->select(1)->PlayAuto(1.0);
            endTips_();
        } else if (mIsTipsStopRequested) {
            mGuideAnimators->select(1)->PlayAuto(1.0);
            mTipState = TipState::Stopped;
        } else if (!mTips.empty()) {
            auto* controller = getSeadController();
            if (controller && controller->isTrig(1)) {
                mGuideAnimators->select(1)->PlayAuto(1.0);
                mSwitchAnimators->select(0)->PlayAuto(1.0);
                mTipState = TipState::SwitchTip;
            }
        }
        break;

    case TipState::SwitchTip:
        if (mIsTipsEndRequested) {
            endTips_();
        } else if (mIsTipsStopRequested) {
            mTipState = TipState::Stopped;
        } else if (mSwitchAnimators->getCurrent()->IsFinished()) {
            updateTipMessage_();
            mSwitchAnimators->select(1)->PlayAuto(1.0);
            mTipTimer = 0.0;
            mTipState = TipState::Wait;
            ++mNumShownTips;
        }
        break;

    case TipState::Stopped:
        if (mIsTipsEndRequested)
            endTips_();
        break;

    default:
        break;
    }
}

// NON_MATCHING: popFront returns null pointers if there are no elements
void ScreenFade::updateTipMessage_() {
    if (mTips.empty()) {
        mLayout->setMessageStringForEachId(
            "T_TipsTitle_00", eui::MessageString(0, sead::WSafeString::cEmptyString.cstr()), true,
            nullptr);
        mLayout->setMessageStringForEachId(
            "T_Tips_00", eui::MessageString(0, sead::WSafeString::cEmptyString.cstr()), true,
            nullptr);
        return;
    }

    const Tip tip = mTips.popFront();
    const sead::FormatFixedSafeString<64> file("Tips/%s", tip.file);
    const auto* messages = eui::MessageMgr::instance()->getMessageSet(file);
    if (!messages)
        return;

    const auto message = messages->tryFindMessage(tip.label);
    // The title is the first page and the text is the second page.
    bool has_next_page = false;
    mLayout->setMessageStringForEachIdWithPage("T_TipsTitle_00", message, &has_next_page, 0, true,
                                               nullptr);
    mLayout->setMessageStringForEachIdWithPage("T_Tips_00", message, &has_next_page, 1, true,
                                               nullptr);
}

void ScreenFade::doDraw_(const eui::DrawInfoEx::RenderBufferInfo* info) {
    ScreenBaseEx::doDraw_(info);
}

void ScreenFade::onOpenStart_() {
    mGuideAnimators->select(0)->Stop(0.0);
    mSwitchAnimators->select(0)->Stop(0.0);
    mTipsInAnimator->StopAtMin();
    mTipsOutAnimator->Disable();
    if (mIsLoading)
        mTitleLogoInAnimator->PlayAuto(1.0);
    else
        mTitleLogoInAnimator->Stop(0.0);
    mTitleLogoOutAnimator->Disable();

    mNumShownTips = 0;
    mTipState = TipState::Init;
    mTipTimer = 0.0;
    mIsOpenEnd = false;
    mIsTipsStopRequested = false;
    mIsTipsEndRequested = false;
    mProgress = 0.0;

    f32 hard_mode_frame = 0.0;
    if (auto* hard_mode_mgr = uking::aoc::HardModeManager::instance()) {
        if (hard_mode_mgr->checkFlag(uking::aoc::HardModeManager::Flag::EnableHardMode))
            hard_mode_frame = 1.0;
    }
    if (mHardModeAnimator)
        mHardModeAnimator->Stop(hard_mode_frame);
    if (mLoadBarHardModeAnimator)
        mLoadBarHardModeAnimator->Stop(hard_mode_frame);

    snd::SoundMgr::instance()->fadeOut(
        getSoundFadeType(mIsLoading, mLayout->getAnimState() == eui::LayoutEx::AnimState_Opened,
                         mFadeType),
        snd::SoundMgr::FadeSource::Fade);
}

void ScreenFade::onOpenEnd_() {}

void ScreenFade::onCloseStart_() {
    if (mIsLoading && !mIsTipsEndRequested)
        endTips_();

    snd::SoundMgr::instance()->fadeIn(
        getSoundFadeType(mIsLoading, mLayout->getAnimState() == eui::LayoutEx::AnimState_Closed,
                         mFadeType),
        snd::SoundMgr::FadeSource::Fade);
}

void ScreenFade::onCloseEnd_() {
    mTips.clear();
    updateTipMessage_();
    setDrawUnitId_(1);
    snd::SoundMgr::instance()->sub_71011FC288();
}

eui::TagProcessor* ScreenFade::doCreateTagProcessor_(sead::Heap* heap) {
    auto* processor = ScreenBaseEx::doCreateTagProcessor_(heap);
    processor->setRubyEnabled(true);
    return processor;
}

bool ScreenFade::isOpenEnd_() {
    // The screen has to be drawn once before it is regarded as opened.
    if (mIsOpenEnd)
        return true;
    if (ScreenBaseEx::isOpenEnd_())
        mIsOpenEnd = true;
    return false;
}

}  // namespace ksys::ui
