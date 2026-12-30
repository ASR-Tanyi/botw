#include "eui/euiLetterAnimControl.h"
#include <cstring>
#include <heap/seadHeap.h>
#include <math/seadMathCalcCommon.h>
#include "eui/euiMessageString.h"
#include "eui/euiMessageTag.h"
#include "eui/euiTagProcessor.h"
#include "eui/euiTextBoxEx.h"

namespace eui {

namespace {

/// The number of characters of an alpha tag.
constexpr s32 cAlphaTagLength = 5;

char16* AllocateText(sead::Heap* heap, u32 length) {
    const size_t size = sizeof(char16) * length;
    return static_cast<char16*>(heap->tryAlloc(size, sizeof(void*)));
}

inline s32 GetChoiceNum(u16 tag_type) {
    if (tag_type == EuiTag_Choice2)
        return 2;
    if (tag_type == EuiTag_Choice3)
        return 3;
    if (tag_type == EuiTag_Choice4)
        return 4;
    return 1;
}

inline s32 GetFlagChoiceNum(u16 tag_type) {
    if (tag_type == EuiTag_FlagChoice4)
        return 4;
    if (tag_type == EuiTag_FlagChoice8)
        return 8;
    return 0;
}

}  // namespace

const char* LetterAnimControl::getClassName() const {
    return "LetterAnimControl";
}

LetterAnimControl::LetterAnimControl() = default;

void LetterAnimControl::reset() {
    mIsStarted = false;
    mDisplayedWidth = 0.0f;
    mDisplayedLength = 0;
    mAutoNextPageWait = 0.0f;
    mPosition = 0.0f;
    mFlags.reset(Flag_AutoNextPage | Flag_HasWait);
    mChoiceNum = 0;

    char16* text = TagProcessor::setAlphaTag(mDisplayedText, false, 0);
    std::memcpy(text, mText, sizeof(char16) * mLength);
    mTextBox->setStringNoPreproces(mDisplayedText, mLength + cAlphaTagLength);
}

void LetterAnimControl::initialize(sead::Heap* heap, TextBoxEx* text_box, LayoutEx* layout) {
    if (text_box->GetStringBufferLength() < text_box->GetStringLength() + 2 * cAlphaTagLength)
        return;

    mName = text_box->GetName();
    mLayout = layout;
    mTextBox = text_box;
    mBufferLength = text_box->GetStringBufferLength();
    mLength = text_box->GetStringLength();

    mText = AllocateText(heap, mBufferLength);
    std::memcpy(mText, text_box->GetString(), sizeof(char16) * mLength);
    mDisplayedText = AllocateText(heap, mBufferLength);
    reset();
}

void LetterAnimControl::setAppTagCallback(AppTagCallback* callback) {
    mAppTagCallback = callback;
}

void LetterAnimControl::setChoiceExcludeCallback(ChoiceExcludeCallback* callback) {
    mChoiceExcludeCallback = callback;
}

inline void LetterAnimControl::setChoices_(const u8* params, s32 num) {
    mChoiceNum = num;
    s32 pos = 0;
    for (s32 i = 0; i < mChoiceNum; ++i) {
        mChoiceLabels[i] = *reinterpret_cast<const s16*>(params + pos);
        mChoiceIndices[i] = i;
        pos += sizeof(s16);
    }

    if (mChoiceNum > 1)
        mDefaultChoice = params[pos++];

    const u8 cancel_choice = params[pos];
    mCancelChoice = cancel_choice < mChoiceNum ? cancel_choice : 0xff;
}

inline void LetterAnimControl::setFlagChoices_(const u8* params, s32 num) {
    mChoiceNum = 0;
    s32 pos = 0;
    for (s32 i = 0; i < num; ++i) {
        const s16 label = *reinterpret_cast<const s16*>(params + pos);
        const u16 flag_size = *reinterpret_cast<const u16*>(params + pos + 2);
        pos += 4;

        if (label >= 0 && mChoiceNum < cMaxChoiceNum) {
            const auto* flag = reinterpret_cast<const char16*>(params + pos);
            if (flag_size == 0 || !mChoiceExcludeCallback ||
                !mChoiceExcludeCallback->invoke(flag, flag_size / sizeof(char16))) {
                mChoiceLabels[mChoiceNum] = label;
                mChoiceIndices[mChoiceNum] = i;
                ++mChoiceNum;
            }
        }
        pos += flag_size;
    }

    const u8 default_choice = params[pos];
    mDefaultChoice = 0;
    for (s32 i = 0; i < mChoiceNum; ++i) {
        if (mChoiceIndices[i] == default_choice)
            mDefaultChoice = i;
    }

    const u8 cancel_choice = params[pos + 1];
    mCancelChoice = 0xff;
    for (s32 i = 0; i < mChoiceNum; ++i) {
        if (mChoiceIndices[i] == cancel_choice)
            mCancelChoice = i;
    }
}

// NON_MATCHING: the functions that handle the choices are inlined differently
void LetterAnimControl::Update(f32 step) {
    if (mFlags.isOn(Flag_AutoNextPage) && mAutoNextPageWait > 0.0f)
        mAutoNextPageWait = sead::Mathf::clampMin(mAutoNextPageWait - step, 0.0f);

    if (!mTextBox || !mIsStarted)
        return;

    if (mWait > 0.0f) {
        if (mFlushMode != FlushMode_All) {
            mWait = sead::Mathf::clampMin(mWait - step, 0.0f);
            return;
        }
        mWait = 0.0f;
    }

    u32 pos = mDisplayedLength;
    if (pos < mLength) {
        f32 width = mDisplayedWidth;
        mPosition += mSpeed * step;

        do {
            const u32 prev_pos = pos;
            const f32 prev_width = width;
            const char16* text = mText + pos;
            const char16 c = *text;
            if (IsMessageTag(c)) {
                const auto* tag = GetMessageTag(&text, text);
                if (tag->group == MessageTagGroup_Eui) {
                    const auto* params = static_cast<const u8*>(tag->getParams());
                    switch (tag->type) {
                    case EuiTag_Wait:
                        mFlags.set(Flag_HasWait);
                        if (mFlushMode != FlushMode_All) {
                            mWait = *reinterpret_cast<const s32*>(params);
                            mPosition = prev_width;
                        }
                        break;
                    case EuiTag_Speed:
                        mSpeed = sead::Mathf::clampMin(
                            *reinterpret_cast<const f32*>(params) * mDefaultSpeed, 1.0f);
                        break;
                    case EuiTag_Flush:
                        flushAllowWait();
                        mWait = 0.0f;
                        break;
                    case EuiTag_AutoNextPage:
                        mFlags.set(Flag_AutoNextPage);
                        mAutoNextPageWait = *reinterpret_cast<const s32*>(params);
                        break;
                    case EuiTag_Choice1:
                    case EuiTag_Choice2:
                    case EuiTag_Choice3:
                    case EuiTag_Choice4:
                        setChoices_(params, GetChoiceNum(tag->type));
                        break;
                    case EuiTag_FlagChoice4:
                    case EuiTag_FlagChoice8:
                        setFlagChoices_(params, GetFlagChoiceNum(tag->type));
                        break;
                    }
                } else if (mAppTagCallback) {
                    mAppTagCallback->invoke(tag);
                }
                pos = CalcTextLength(mText, text);
            } else {
                if (c >= ' ')
                    width += mTextBox->GetFont()->GetCharWidth(c) + mTextBox->GetCharSpace();
                ++pos;
            }

            if (mWait > 0.0f) {
                std::memcpy(mDisplayedText, mText, sizeof(char16) * pos);
                char16* out = TagProcessor::setAlphaTag(mDisplayedText + pos, false, 0);
                std::memcpy(out, mText + pos, sizeof(char16) * (mLength - pos));
                mTextBox->setStringNoPreproces(mDisplayedText, mLength + cAlphaTagLength);
                mDisplayedWidth = prev_width;
                mDisplayedLength = pos;
                return;
            }

            const bool is_control = c < ' ';
            if (!(mPosition > width) && !is_control && mFlushMode == FlushMode_None) {
                // Fade in the last letter.
                const f32 alpha = sead::Mathf::clamp(
                    1.0f - (width - mPosition) / (width - prev_width), 0.0f, 1.0f);
                std::memcpy(mDisplayedText, mText, sizeof(char16) * prev_pos);
                char16* out =
                    TagProcessor::setAlphaTag(mDisplayedText + prev_pos, false, s32(alpha * 255));
                *out++ = c;
                out = TagProcessor::setAlphaTag(out, false, 0);
                std::memcpy(out, mText + (prev_pos + 1), sizeof(char16) * (mLength - prev_pos - 1));
                mTextBox->setStringNoPreproces(mDisplayedText, mLength + 2 * cAlphaTagLength);
                if (prev_pos > mDisplayedLength) {
                    mDisplayedWidth = prev_width;
                    mDisplayedLength = prev_pos;
                }
                return;
            }
        } while (pos < mLength);
    }

    mTextBox->setStringNoPreproces(mText, mLength);
    mDisplayedLength = mLength;
    mIsStarted = false;
    mFlushMode = FlushMode_None;
    mSpeed = mDefaultSpeed;
}

void LetterAnimControl::start() {
    mIsStarted = true;
}

void LetterAnimControl::setSpeed(f32 speed) {
    mSpeed = speed;
    mDefaultSpeed = speed;
}

void LetterAnimControl::flush() {
    mFlushMode = FlushMode_All;
}

void LetterAnimControl::flushAllowWait() {
    if (mFlushMode != FlushMode_All)
        mFlushMode = FlushMode_AllowWait;
}

// NON_MATCHING: one store is in a different position
bool LetterAnimControl::changeText(const char16* text, u16 length, u32 page) {
    bool has_page = false;
    mLength = mTextBox->setStringWithPage(text, length, &has_page, page, true, nullptr);

    if (mTextBox->GetStringBufferLength() < mTextBox->GetStringLength() + 2 * cAlphaTagLength) {
        mText[0] = 0;
        mLength = 0;
        reset();
        return false;
    }

    std::memcpy(mText, mTextBox->GetString(), sizeof(char16) * mLength);
    reset();
    return has_page;
}

bool LetterAnimControl::changeText(const MessageString& message, u32 page) {
    return changeText(message.getText(), message.getLength(), page);
}

}  // namespace eui
