#include "KingSystem/Sound/sndBgm.h"
#include <thread/seadCriticalSection.h>

namespace ksys::snd {

BgmList::BgmList() = default;

inline BgmList::Entry* BgmList::findEntry(BgmType type) {
    for (auto& entry : mEntries) {
        if (s32(entry.bgm->getType()) == s32(type))
            return &entry;
    }
    return nullptr;
}

void BgmList::release(BgmType type) {
    const auto lock = sead::makeScopedLock(mCS);

    auto* entry = findEntry(type);
    if (entry && entry->ref_count != 0)
        --entry->ref_count;
}

Bgm* BgmList::find(BgmType type) {
    const auto lock = sead::makeScopedLock(mCS);

    auto* entry = findEntry(type);
    return entry ? entry->bgm : nullptr;
}

}  // namespace ksys::snd
