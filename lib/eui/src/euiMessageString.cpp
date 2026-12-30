#include "eui/euiMessageString.h"

namespace eui {

namespace {

constexpr char16 cTagBegin = 0xe;
constexpr char16 cTagEnd = 0xf;

bool IsTag(char16 c) {
    return c == cTagBegin || c == cTagEnd;
}

const char16* SkipTag(const char16* text) {
    if (*text == cTagEnd)
        return text + 3;
    // The group, the type and the size of the parameters are followed by the parameters.
    return reinterpret_cast<const char16*>(reinterpret_cast<const u8*>(text) + text[3]) + 4;
}

}  // namespace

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
        while (text < end && IsTag(*text))
            text = SkipTag(text);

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
