#include "eui/euiGrammar.h"

namespace eui {

/// Reads a string from the parameters of a tag. Strings begin with their size in bytes.
static MessageString ReadString(const u8* params, u32* offset) {
    const uintptr_t base = reinterpret_cast<uintptr_t>(params);
    const u16 size = *reinterpret_cast<const u16*>(base + *offset);
    *offset += sizeof(u16);
    const auto* text = reinterpret_cast<const char16*>(base + *offset);
    *offset += size;
    return MessageString(size / sizeof(char16), text);
}

void Grammar::setWordAttrFromTag(WordAttr* attr, const MessageTagInfo& tag) {
    const auto* params = static_cast<const u8*>(tag.getParams());
    attr->_0 = params[0];
    attr->_1 = params[1];
    attr->_2 = params[2];
    attr->_3 = params[3];
}

// NON_MATCHING: regalloc
bool Grammar::findWordAttrTag(WordAttr* attr, const MessageString& word) {
    const char16* text = word.getText();
    if (!text)
        return false;

    const char16* end = text + word.getLength();
    while (text < end) {
        if (IsMessageTag(*text)) {
            const auto* tag = GetMessageTag(&text, text);
            if (tag->group == MessageTagGroup_Grammar && tag->type == GrammarTag_WordAttr) {
                setWordAttrFromTag(attr, *tag);
                return true;
            }
        } else {
            ++text;
        }
    }
    return false;
}

void Grammar::setGenderInfoFromTag(GenderInfo* info, const MessageTagInfo& tag) {
    const auto* params = static_cast<const u8*>(tag.getParams());
    u32 offset = 0;
    info->texts[0] = ReadString(params, &offset);
    info->texts[1] = ReadString(params, &offset);
    info->texts[2] = ReadString(params, &offset);
}

void Grammar::setCountInfoFromTag(CountInfo* info, const MessageTagInfo& tag) {
    const auto* params = static_cast<const u8*>(tag.getParams());
    u32 offset = 0;
    info->texts[0] = ReadString(params, &offset);
    info->texts[1] = ReadString(params, &offset);
    info->texts[2] = ReadString(params, &offset);
}

void Grammar::setPatchimInfoFromTag(PatchimInfo* info, const MessageTagInfo& tag) {
    const auto* params = static_cast<const u8*>(tag.getParams());
    info->is_ro = tag.type == GrammarTag_PatchimRo;
    u32 offset = 0;
    info->with_patchim = ReadString(params, &offset);
    info->without_patchim = ReadString(params, &offset);
}

bool Grammar::isStringEndWithPatchim(const char16* text, u32 length, bool is_ro) {
    char16 last_char = 0;
    const char16* end = text + length;
    while (text < end) {
        const char16 c = *text;
        if (IsMessageTag(c)) {
            GetMessageTag(&text, text);
            continue;
        }

        // Ignore whitespace.
        if (c != ' ' && c != '\r' && c != '\n' && c != u'\u3000')
            last_char = c;
        ++text;
    }

    if (!last_char)
        return false;

    if (last_char >= 0xac00 && last_char <= 0xd7a3) {
        const s32 patchim = (last_char - 0xac00) % 28;
        // 8 is rieul.
        const bool has_patchim = patchim != 0;
        const bool is_accepted = patchim != 8 || !is_ro;
        return has_patchim && is_accepted;
    }

    if (!(last_char >= '0' && last_char <= '9') && (last_char < u'\uff10' || last_char > u'\uff19'))
        return true;

    const s32 digit = last_char + (last_char <= '9' ? -'0' : -u'\uff10');
    if (is_ro) {
        switch (digit) {
        case 0:
        case 3:
        case 6:
            return true;
        default:
            return false;
        }
    }

    switch (digit) {
    case 2:
    case 4:
    case 5:
    case 9:
        return false;
    default:
        return true;
    }
}

}  // namespace eui
