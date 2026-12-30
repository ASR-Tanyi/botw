#pragma once

#include <basis/seadTypes.h>
#include "message/seadMessageSet.h"

namespace eui {

using MessageTagInfo = sead::MessageSet<char16>::TagInfo;

/// The first characters of tags.
constexpr char16 cMessageTagBegin = 0xe;
constexpr char16 cMessageTagEnd = 0xf;

enum MessageTagGroup {
    MessageTagGroup_System = 0,
    MessageTagGroup_Eui = 1,
    MessageTagGroup_Grammar = 201,
};

enum SystemTag {
    SystemTag_Ruby = 0,
    SystemTag_Font = 1,
    SystemTag_Size = 2,
    SystemTag_Color = 3,
    SystemTag_PageBreak = 4,
    // The following tags are only created by the tag processor.
    SystemTag_Alpha = 0x80,
    SystemTag_PictFont = 0x81,
    SystemTag_Skip = 0x82,
    SystemTag_FitWidth = 0x83,
};

enum EuiTag {
    EuiTag_Wait = 0,
    EuiTag_Speed = 1,
    EuiTag_Flush = 2,
    EuiTag_AutoNextPage = 3,
    EuiTag_Choice2 = 4,
    EuiTag_Choice3 = 5,
    EuiTag_Choice4 = 6,
    EuiTag_PictFont = 7,
    EuiTag_FlagChoice4 = 8,
    EuiTag_FlagChoice8 = 9,
    EuiTag_Choice1 = 10,
};

inline bool IsMessageTag(char16 c) {
    return c == cMessageTagBegin || c == cMessageTagEnd;
}

/// Gets the tag at the beginning of a text.
/// @param next  [out] The text after the tag.
/// @return null if the text does not begin with a tag.
inline const MessageTagInfo* GetMessageTag(const char16** next, const char16* text) {
    const auto* tag = reinterpret_cast<const MessageTagInfo*>(text);
    switch (*text) {
    case cMessageTagBegin:
        *next = reinterpret_cast<const char16*>(static_cast<const u8*>(tag->getParams()) +
                                                tag->param_size);
        return tag;
    case cMessageTagEnd:
        *next = text + 3;
        return tag;
    default:
        *next = text;
        return nullptr;
    }
}

/// @return the number of characters between two positions of a text.
inline s32 CalcTextLength(const char16* begin, const char16* end) {
    return (reinterpret_cast<intptr_t>(end) - reinterpret_cast<intptr_t>(begin)) /
           intptr_t(sizeof(char16));
}

}  // namespace eui
