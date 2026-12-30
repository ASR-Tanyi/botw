#pragma once

#include <eui/euiMessageString.h>
#include <prim/seadSafeString.h>
#include "KingSystem/System/UI/ScreenBaseEx.h"

namespace eui {
class CapturePane;
}

namespace ksys::ui {

/// Shows the messages of monks, titles of blessings and the names of shrines.
class ScreenMainDungeon : public ScreenBaseEx {
    SEAD_RTTI_OVERRIDE(ScreenMainDungeon, ScreenBaseEx)
public:
    ScreenMainDungeon();
    ~ScreenMainDungeon() override;

    enum class Result {
        Ok = 0,
        MessageSetNotFound = 1,
        MessageNotFound = 2,
        SubTextMessageSetNotFound = 3,
        SubTextMessageNotFound = 4,
    };

    /// @param title_file     The message set of the title.
    /// @param sub_text_file  The message set of the text that is shown behind the title.
    Result setTitle(const sead::SafeString& title_file, const sead::SafeString& title_label,
                    const sead::SafeString& sub_text_file, const sead::SafeString& sub_text_label);
    Result setMessage(const sead::SafeString& file, const sead::SafeString& label);
    void openMessage();
    void openTitle();
    void openLocationName();

    bool isMessageEnd() const { return mMessageState == State::End; }
    bool isTitleEnd() const { return mTitleState == State::End; }
    bool isLocationNameEnd() const { return mLocationNameState == State::End; }

protected:
    enum class State : u32 {
        /// There are pages left.
        ShowPage = 0,
        /// The last page is shown.
        ShowLastPage = 1,
        Start = 2,
        End = 3,
    };

    struct Text {
        /* 0x000 */ eui::MessageString string;
        /* 0x010 */ sead::FixedSafeString<256> file;
        /* 0x128 */ sead::FixedSafeString<256> label;
    };

    const char* getLayoutName_() const override;
    eui::TagProcessor* doCreateTagProcessor_(sead::Heap* heap) override;
    void onInitialize_(sead::Heap* heap) override;
    void onUpdate_() override;
    void onCloseEnd_() override;

private:
    /* 0x2fc */ State mMessageState = State::End;
    /* 0x300 */ State mTitleState = State::End;
    /* 0x304 */ State mLocationNameState = State::End;
    /* 0x308 */ s32 mPage = 0;
    /* 0x310 */ Text mMessage;
    /* 0x550 */ Text mTitle;
    /* 0x790 */ Text mSubText;
    /* 0x9d0 */ eui::LayoutEx* mMessageLayout = nullptr;
    /* 0x9d8 */ eui::LayoutEx* mTitleLayout = nullptr;
    /* 0x9e0 */ eui::LayoutEx* mLocationNameLayout = nullptr;
    /* 0x9e8 */ eui::TagProcessor* mMessageTagProcessor = nullptr;
    /* 0x9f0 */ eui::CapturePane* mMessageCapturePane = nullptr;
    /* 0x9f8 */ eui::CapturePane* mMessageCapturePane1 = nullptr;
    /* 0xa00 */ eui::CapturePane* mTitleCapturePane = nullptr;
    /* 0xa08 */ eui::CapturePane* mLocationNameCapturePane = nullptr;
};
static_assert(sizeof(ScreenMainDungeon) == 0xa10);

}  // namespace ksys::ui
