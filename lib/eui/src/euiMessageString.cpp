#include "eui/euiMessageString.h"
#include "eui/euiMessageTag.h"

namespace eui {

MessageString::MessageString() = default;

MessageString::MessageString(s32 length, const char16* text) : mText(text), mLength(length) {}

MessageString::MessageString(const sead::WSafeString& text)
    : mText(text.cstr()), mLength(text.calcLength()) {}

MessageString::MessageString(const MessageString& other)
    : mText(other.mText), mLength(other.mLength) {}

MessageString& MessageString::operator=(const MessageString& other) {
    mText = other.mText;
    mLength = other.mLength;
    return *this;
}

// NON_MATCHING: different loop structure
bool MessageString::tryMakeTagStrippedString(sead::BufferedSafeStringBase<char16>* string) const {
    char16* const buffer = string->getBuffer();
    const s32 buffer_size = string->getBufferSize();
    const char16* text = mText;
    const char16* const end = mText + mLength;

    for (s32 i = 0; i < buffer_size; ++i) {
        while (text < end && IsMessageTag(*text))
            GetMessageTag(&text, text);

        if (text >= end) {
            buffer[i] = 0;
            return true;
        }
        buffer[i] = *text++;
    }

    buffer[buffer_size - 1] = 0;
    return false;
}

}  // namespace eui
