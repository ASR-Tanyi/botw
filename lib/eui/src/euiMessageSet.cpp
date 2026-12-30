#include "eui/euiMessageSet.h"
#include <libms.h>

namespace sead {

template <>
inline const char16* MessageSet<char16>::getText_(s32 idx) const {
    if (u32(mTextNum) <= u32(idx))
        return nullptr;
    return static_cast<const char16*>(LMS_GetText(mMessage, idx));
}

}  // namespace sead

namespace eui {

MessageSet::MessageSet() = default;

MessageString MessageSet::findMessage(const char* label) const {
    const s32 idx = LMS_GetTextIndexByLabel(mMessage, label);
    if (idx < 0)
        return {};
    return {calcTextLength_(idx), getText_(idx)};
}

MessageString MessageSet::tryFindMessage(const char* label) const {
    const s32 idx = LMS_GetTextIndexByLabel(mMessage, label);
    if (idx < 0)
        return {};
    return {calcTextLength_(idx), getText_(idx)};
}

bool MessageSet::hasMessage(const char* label) const {
    return LMS_GetTextIndexByLabel(mMessage, label) >= 0;
}

}  // namespace eui
