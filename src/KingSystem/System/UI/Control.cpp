#include "KingSystem/System/UI/Control.h"
#include <eui/euiButtonGroup.h>
#include <eui/euiLayoutEx.h>
#include "KingSystem/System/UI/ScreenBaseEx.h"

namespace ksys::ui {

const frm::State<Control> Control::StateID_Init{"::StateID_Init", &Control::initEnter,
                                                &Control::initRun, &Control::initLeave,
                                                &Control::initReceiveMessage};

Control::Control(eui::LayoutEx* layout) : mStateMachine(this, StateID_Init) {
    mName = layout->GetRootPane()->GetName();
    mLayout = layout;
    mEvents = 0;
}

bool Control::requestOpen(bool play_anim) {
    if (!mOpenAnimator)
        return false;

    if (mState == State::Closed || isCloseOrClosing_())
        mState = play_anim ? State::OpenRequested : State::SkipOpenRequested;
    else if (isOpenOrOpening_())
        return false;
    return true;
}

bool Control::requestClose(bool play_anim) {
    if (!mOpenAnimator && !mCloseAnimator)
        return false;

    if (mState == State::Opened || isOpenOrOpening_())
        mState = play_anim ? State::CloseRequested : State::SkipCloseRequested;
    else if (isCloseOrClosing_())
        return false;
    return true;
}

bool Control::open(bool play_anim) {
    if (!mOpenAnimator)
        return false;

    if (mState == State::Closed || isCloseOrClosing_()) {
        if (play_anim)
            mLayout->startAnimOpenImpl_(false, eui::LayoutEx::OpenAnim_Play, true);
        else
            mLayout->startAnimOpenImpl_(false, eui::LayoutEx::OpenAnim_Skip, true);
        mState = State::Opening;
    } else if (isOpenOrOpening_()) {
        return false;
    }
    return true;
}

bool Control::close(bool play_anim) {
    if (!mOpenAnimator && !mCloseAnimator)
        return false;

    if (mState == State::Opened || isOpenOrOpening_()) {
        if (play_anim)
            mLayout->startAnimCloseImpl_(false, false);
        else
            mLayout->startAnimCloseImpl_(false, true);
        mState = State::Closing;
    } else if (isCloseOrClosing_()) {
        return false;
    }
    return true;
}

void Control::initEnter() {}

void Control::initRun() {}

void Control::initLeave() {}

s32 Control::getControlNum_(s32 def_idx) const {
    return mScreen->getControlNum(def_idx);
}

eui::AnimButton* Control::findButtonByTag_(s32 tag) const {
    return mScreen->getButtonGroup()->FindButtonByTag(tag);
}

bool Control::isHold_(u32 mask) const {
    return mScreen->isHold(mask);
}

bool Control::isTrig_(u32 mask) const {
    return mScreen->isTrig(mask);
}

f32 Control::getAnimationStep_() const {
    return mScreen->getAnimationStep();
}

void Control::initialize(sead::Heap* heap) {
    mScreen = sead::DynamicCast<ScreenBaseEx>(mLayout->getScreen());
    mOpenAnimator = mLayout->getOpenAnimator();
    mCloseAnimator = mLayout->getCloseAnimator();
    onInitialize_(heap);
}

void Control::update() {
    mEvents = 0;
    if (!mIsUpdateEnabled)
        return;

    if (mState == State::SkipOpenRequested)
        skipOpen_();
    else {
        if (mState == State::OpenRequested)
            openStart_(false);
        if (mState == State::Opening && isOpenEnd_())
            openEnd_();
    }

    if (mOpenAnimator && !mIsUpdatedWhileClosed && mState == State::Closed)
        return;

    onUpdate_();

    if (mState == State::SkipCloseRequested) {
        skipClose_();
        return;
    }
    if (mState == State::CloseRequested)
        closeStart_(false);
    if (mState == State::Closing && isCloseEnd_())
        closeEnd_();
}

void Control::openStart_(bool skip_anim) {
    mEvents.set(u8(Event::OpenStart));
    if (skip_anim)
        mLayout->startAnimOpenImpl_(false, eui::LayoutEx::OpenAnim_Skip, true);
    else
        mLayout->startAnimOpenImpl_(false, eui::LayoutEx::OpenAnim_Play, true);
    mState = State::Opening;
    handleControlOpenStart_();
}

bool Control::isOpenEnd_() const {
    return mState == State::Opening && mLayout->isAnimOpenEnd(false);
}

void Control::openEnd_() {
    mEvents.set(u8(Event::OpenEnd));
    mState = State::Opened;
    handleControlOpenEnd_();
}

void Control::skipOpen_() {
    openStart_(true);
    openEnd_();
}

void Control::closeStart_(bool skip_anim) {
    mEvents.set(u8(Event::CloseStart));
    if (skip_anim)
        mLayout->startAnimCloseImpl_(false, true);
    else
        mLayout->startAnimCloseImpl_(false, false);
    mState = State::Closing;
    handleControlCloseStart_();
}

bool Control::isCloseEnd_() const {
    return mState == State::Closing && mLayout->isAnimCloseEnd(false);
}

void Control::closeEnd_() {
    mEvents.set(u8(Event::CloseEnd));
    mState = State::Closed;
    handleControlCloseEnd_();
}

void Control::skipClose_() {
    closeStart_(true);
    closeEnd_();
}

}  // namespace ksys::ui
