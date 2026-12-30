#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

namespace eui {

/// A text that may contain tags.
class MessageString {
public:
    MessageString();
    MessageString(s32 length, const char16* text);
    explicit MessageString(const sead::WSafeString& text);
    MessageString(const MessageString& other);
    MessageString& operator=(const MessageString& other);

    /// @return whether the buffer was large enough.
    bool tryMakeTagStrippedString(sead::BufferedSafeStringBase<char16>* string) const;

    const char16* getText() const { return mText; }
    s32 getLength() const { return mLength; }

private:
    const char16* mText = nullptr;
    s32 mLength = 0;
};

}  // namespace eui
