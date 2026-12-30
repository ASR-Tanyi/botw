#pragma once

#include <eui/euiMessageSet.h>
#include <eui/euiMessageString.h>
#include "KingSystem/System/UI/ScreenBaseEx.h"

namespace ksys::ui {

/// Shows the subtitles of demos.
class ScreenDemoMessage : public ScreenBaseEx {
    SEAD_RTTI_OVERRIDE(ScreenDemoMessage, ScreenBaseEx)
public:
    ScreenDemoMessage();

    enum class Result {
        Ok = 0,
        MessageSetNotFound = 1,
        MessageNotFound = 2,
    };

    Result setMessage(const sead::SafeString& file, const sead::SafeString& label);
    /// Closes the screen if there are pages left. It is opened again with the next page.
    void goToNextPage();
    void skipPages();
    void requestUpdateMessage();

    const sead::SafeString& getMessageFile() const { return mMessageFile; }
    const sead::SafeString& getMessageLabel() const { return mMessageLabel; }

protected:
    const char* getLayoutName_() const override { return "MessageDemo_00"; }
    eui::TagProcessor* doCreateTagProcessor_(sead::Heap* heap) override;
    void onInitialize_(sead::Heap* heap) override;
    void onUpdate_() override;
    void onOpenStart_() override;
    void onCloseEnd_() override;

private:
    void setPageText_();

    /* 0x300 */ eui::MessageString mMessage;
    /* 0x310 */ const eui::MessageSet* mMessageSet = nullptr;
    /* 0x318 */ sead::FixedSafeString<256> mMessageFile;
    /* 0x430 */ sead::FixedSafeString<256> mMessageLabel;
    /// The page that is shown next. -1 if there are no pages left.
    /* 0x548 */ s32 mPage = -1;
    /* 0x550 */ eui::Animator* mPosAnimator = nullptr;
    /* 0x558 */ bool mIsUpdateRequested = false;
    /* 0x559 */ bool mIsAlternativePos = false;
};
static_assert(sizeof(ScreenDemoMessage) == 0x560);

}  // namespace ksys::ui
