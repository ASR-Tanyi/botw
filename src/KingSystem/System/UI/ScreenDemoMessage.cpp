#include "KingSystem/System/UI/ScreenDemoMessage.h"
#include <eui/euiAnimator.h>
#include <eui/euiMessageMgr.h>
#include <eui/euiMessageSet.h>
#include "KingSystem/System/UI/TagProcessor.h"

namespace ksys::ui {

ScreenDemoMessage::ScreenDemoMessage() = default;

ScreenDemoMessage::Result ScreenDemoMessage::setMessage(const sead::SafeString& file,
                                                        const sead::SafeString& label) {
    mMessageSet = eui::MessageMgr::instance()->getMessageSet(file);
    if (!mMessageSet)
        return Result::MessageSetNotFound;

    mMessage = mMessageSet->tryFindMessage(label.cstr());
    mMessageFile = file;
    mMessageLabel = label;
    if (!mMessage.getText())
        return Result::MessageNotFound;

    mPage = 0;
    return Result::Ok;
}

void ScreenDemoMessage::goToNextPage() {
    if (mPage != -1)
        close(CloseOption_1);
}

void ScreenDemoMessage::skipPages() {
    mPage = -1;
}

void ScreenDemoMessage::requestUpdateMessage() {
    mIsUpdateRequested = true;
}

void ScreenDemoMessage::onInitialize_(sead::Heap* heap) {
    mPosAnimator = mLayout->tryCreateAnimatorAutoWithWarning("Pos", true);
    if (mPosAnimator)
        mPosAnimator->Stop(0.0);
}

eui::TagProcessor* ScreenDemoMessage::doCreateTagProcessor_(sead::Heap* heap) {
    auto* processor = ScreenBaseEx::doCreateTagProcessor_(heap);
    processor->setRubyEnabled(true);
    return processor;
}

inline void ScreenDemoMessage::setPageText_() {
    if (!mMessage.getText())
        return;

    bool has_next_page = false;
    mLayout->setMessageStringForEachIdWithPage("T_Message_00", mMessage, &has_next_page, mPage,
                                               true, nullptr);
    requestCapture_();
    mPage = has_next_page ? mPage + 1 : -1;
}

void ScreenDemoMessage::onUpdate_() {
    if (mIsUpdateRequested) {
        mPage = 0;
        setPageText_();
        mIsUpdateRequested = false;
    }
}

void ScreenDemoMessage::onOpenStart_() {
    setPageText_();
    if (mPosAnimator)
        mPosAnimator->Stop(mIsAlternativePos ? 1.0 : 0.0);
}

void ScreenDemoMessage::onCloseEnd_() {
    if (mPage != -1)
        open(OpenOption_1);
}

}  // namespace ksys::ui
