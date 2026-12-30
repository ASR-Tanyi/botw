#pragma once

#include <container/seadSafeArray.h>
#include <prim/seadBitFlag.h>
#include <prim/seadDelegate.h>
#include "eui/euiControlBase.h"
#include "message/seadMessageSet.h"

namespace sead {
class Heap;
}

namespace eui {

class MessageString;
class TextBoxEx;

/// Displays the text of a text box letter by letter.
class LetterAnimControl : public ControlBase {
public:
    using AppTagCallback = sead::IDelegate1<const sead::MessageSet<char16>::TagInfo*>;
    /// Returns whether a choice should not be available.
    using ChoiceExcludeCallback = sead::IDelegate2R<const char16*, u16, bool>;

    enum Flag : u8 {
        Flag_AutoNextPage = 1 << 0,
        Flag_HasWait = 1 << 1,
    };

    enum FlushMode : u8 {
        FlushMode_None = 0,
        /// The whole text is displayed immediately except for waits.
        FlushMode_AllowWait = 1,
        FlushMode_All = 2,
    };

    const char* getClassName() const override;
    NN_RUNTIME_TYPEINFO(ControlBase)

    LetterAnimControl();
    ~LetterAnimControl() override = default;

    void initialize(sead::Heap* heap, TextBoxEx* text_box, LayoutEx* layout);
    void setAppTagCallback(AppTagCallback* callback);
    void setChoiceExcludeCallback(ChoiceExcludeCallback* callback);

    void Update(f32 step) override;

    void reset();
    void start();
    void setSpeed(f32 speed);
    void flush();
    void flushAllowWait();

    /// @return whether the text has the page.
    bool changeText(const char16* text, u16 length, u32 page);
    bool changeText(const MessageString& message, u32 page);

    u8 getChoiceNum() const { return mChoiceNum; }
    u16 getChoiceLabel(s32 idx) const { return mChoiceLabels[idx]; }
    const char16* getText() const { return mText; }
    u16 getLength() const { return mLength; }

private:
    static constexpr s32 cMaxChoiceNum = 4;

    void setChoices_(const u8* params, s32 num);
    void setFlagChoices_(const u8* params, s32 num);

    /* 0x28 */ TextBoxEx* mTextBox = nullptr;
    /* 0x30 */ char16* mText = nullptr;
    /* 0x38 */ char16* mDisplayedText = nullptr;
    /* 0x40 */ f32 mSpeed = 0.0f;
    /* 0x44 */ f32 mDefaultSpeed = 0.0f;
    /* 0x48 */ f32 mDisplayedWidth = 0.0f;
    /* 0x4c */ f32 mWait = 0.0f;
    /* 0x50 */ f32 mAutoNextPageWait = 0.0f;
    /// Letters whose position is lower than this are visible.
    /* 0x54 */ f32 mPosition = 0.0f;
    /* 0x58 */ u16 mDisplayedLength = 0;
    /* 0x5a */ u16 mBufferLength = 0;
    /* 0x5c */ u16 mLength = 0;
    /* 0x5e */ bool mIsStarted = false;
    /* 0x5f */ sead::BitFlag8 mFlags = 0;
    /* 0x60 */ u8 mFlushMode = FlushMode_None;
    /* 0x61 */ u8 mChoiceNum = 0;
    /* 0x62 */ u8 mDefaultChoice = 0;
    /* 0x63 */ u8 mCancelChoice = 0xff;
    /* 0x64 */ sead::SafeArray<u8, cMaxChoiceNum> mChoiceIndices{};
    /* 0x68 */ sead::SafeArray<s16, cMaxChoiceNum> mChoiceLabels{};
    /* 0x70 */ AppTagCallback* mAppTagCallback = nullptr;
    /* 0x78 */ ChoiceExcludeCallback* mChoiceExcludeCallback = nullptr;
};
static_assert(sizeof(LetterAnimControl) == 0x80);

}  // namespace eui
