#pragma once

#include <basis/seadTypes.h>
#include <prim/seadStringBuilder.h>
#include "eui/euiMessageString.h"
#include "eui/euiMessageTag.h"

namespace eui {

enum GrammarTag {
    GrammarTag_WordAttr = 0,
    // The word before the tag does not count as a word that ends with a final consonant if the
    // consonant is rieul.
    GrammarTag_PatchimRo = 8,
};

/// Functions for choosing the form of a word.
class Grammar {
public:
    struct WordAttr {
        u8 _0;
        u8 _1;
        u8 _2;
        u8 _3;
    };

    /// The forms of a word that depend on the grammatical gender of another word.
    struct GenderInfo {
        MessageString texts[3];
    };

    /// The forms of a word that depend on the number of things.
    struct CountInfo {
        MessageString texts[3];
    };

    /// The forms of a Korean particle that depend on the last syllable of the previous word.
    struct PatchimInfo {
        bool is_ro;
        MessageString with_patchim;
        MessageString without_patchim;
    };

    static void setWordAttrFromTag(WordAttr* attr, const MessageTagInfo& tag);
    /// Gets the attributes of the word from the first tag in its text.
    static bool findWordAttrTag(WordAttr* attr, const MessageString& word);
    /// @return an index into CountInfo::texts.
    static s32 getWordAttrCount(s32 count);

    static void setGenderInfoFromTag(GenderInfo* info, const MessageTagInfo& tag);
    static void setCountInfoFromTag(CountInfo* info, const MessageTagInfo& tag);
    static void setPatchimInfoFromTag(PatchimInfo* info, const MessageTagInfo& tag);

    /// Writes a number whose digits are grouped the way it is common in the current language.
    /// @return the length or -1 if the buffer is too small.
    static s32 formatNumberWithDelimiter(sead::StringBuilderBase<char>* builder, u64 number);

    /// Checks whether the last syllable of a Korean text has a final consonant (patchim).
    /// @param is_ro  Whether rieul does not count.
    static bool isStringEndWithPatchim(const char16* text, u32 length, bool is_ro);
};

}  // namespace eui
