#include "KingSystem/System/UI/ScreenMessage3D.h"
#include <eui/euiAnimator.h>
#include <eui/euiMessageMgr.h>
#include <eui/euiMessageSet.h>
#include <eui/euiTextBoxEx.h>
#include <prim/seadScopedLock.h>

namespace ksys::ui {

ScreenMessage3D::ScreenMessage3D() = default;

void ScreenMessage3D::doDraw_(const eui::DrawInfoEx::RenderBufferInfo* info) {
    ScreenBaseEx::doDraw_(info);
}

ScreenMessage3D::Result ScreenMessage3D::setMessage(const sead::SafeString& file,
                                                    const sead::SafeString& label) {
    const auto* messages = eui::MessageMgr::instance()->getMessageSet(file);
    if (!messages)
        return Result::MessageSetNotFound;

    mMessage = messages->tryFindMessage(label.cstr());
    return mMessage.getText() ? Result::Ok : Result::MessageNotFound;
}

inline void ScreenMessage3D::Balloon::close() {
    if (isClosing())
        return;
    const auto* open_animator = layout->getOpenAnimator();
    if (!open_animator)
        return;

    if (open_animator->IsPlaying()) {
        layout->startAnimOpenImpl_(false, eui::LayoutEx::OpenAnim_Skip, true);
        layout->startAnimCloseImpl_(false, true);
        if (pane)
            pane->SetTranslate(100000.0, 0.0, 0.0);
        state = State::Closed;
    } else {
        layout->startAnimCloseImpl_(false, false);
        state = State::Closing;
    }
}

void ScreenMessage3D::closeBalloon(act::BaseProc* proc, bool reset) {
    const auto lock = sead::makeScopedLock(mCS);

    if (!proc)
        return;

    for (s32 i = 0; i < cNumBalloons; ++i) {
        if (mBalloons[i]->link.hasProc() && mBalloons[i]->link.hasProcById(proc)) {
            mBalloons[i]->close();
            if (reset)
                mBalloons[i]->link.reset();
            break;
        }
    }
}

// NON_MATCHING: regalloc
void ScreenMessage3D::closeAllBalloons(bool reset) {
    const auto lock = sead::makeScopedLock(mCS);

    for (s32 i = 0; i < cNumBalloons; ++i) {
        if (!mBalloons[i]->link.hasProc())
            continue;
        mBalloons[i]->close();
        if (reset)
            mBalloons[i]->link.reset();
    }
}

bool ScreenMessage3D::hasBalloon(act::BaseProc* proc) const {
    if (!isOpened())
        return false;

    for (s32 i = 0; i < cNumBalloons; ++i) {
        if (mBalloons[i]->link.hasProcById(proc))
            return true;
    }
    return false;
}

void ScreenMessage3D::onCloseEnd_() {
    for (s32 i = 0; i < cNumBalloons; ++i)
        mBalloons[i]->reset();
}

void ScreenMessage3D::Balloon::reset() {
    if (link.hasProc())
        link.reset();
    _54 = 0.0;
    _4c = -1;
    _a8 = false;
    text_box->setStringNoPreproces(sead::WSafeString::cEmptyString.cstr(), 0);
    if (animator)
        animator->StopAtMin();
    if (layout) {
        layout->startAnimOpenImpl_(false, eui::LayoutEx::OpenAnim_Skip, true);
        layout->startAnimCloseImpl_(false, true);
    }
    state = State::Closed;
}

void ScreenMessage3D::onBeforeStageGen_() {
    for (s32 i = 0; i < cNumBalloons; ++i)
        mBalloons[i]->reset();
}

}  // namespace ksys::ui
