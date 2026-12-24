#include "Game/Sound/sndBossBgmMgr.h"
#include <mutex>
#include "KingSystem/ActorSystem/actActor.h"

namespace uking {

BossBgmMgr::BossBgmMgr() = default;

BossBgmMgr::~BossBgmMgr() = default;

void BossBgmMgr::reset() {
    for (auto& entry : mEntries)
        entry.reset();
}

inline s32 BossBgmMgr::findEntryIndex(ksys::act::Actor* actor) const {
    const u32 id = actor->getId();
    for (s32 i = 0; i < mEntries.size(); ++i) {
        if (id == mEntries(i).actor_id)
            return i;
    }
    return -1;
}

void BossBgmMgr::registerActor(ksys::act::Actor* actor, const BossType& type) {
    std::lock_guard<ksys::util::SpinLock> lock(mLock);

    s32 idx = -1;
    for (s32 i = 0; i < mEntries.size(); ++i) {
        if (mEntries(i).link.hasProcById(actor)) {
            mEntries(i).unregistered = false;
            mEntries(i).order = ++mLastOrder;
            return;
        }
        if (idx < 0 && !mEntries(i).link.hasProc())
            idx = i;
    }

    if (idx < 0)
        return;

    auto& entry = mEntries[idx];
    entry.reset();
    entry.link.acquire(actor, false);
    entry.type = type;
    entry.actor_id = actor->getId();
    entry.order = ++mLastOrder;
}

void BossBgmMgr::unregisterActor(ksys::act::Actor* actor) {
    std::lock_guard<ksys::util::SpinLock> lock(mLock);

    const s32 idx = findEntryIndex(actor);
    if (idx >= 0)
        mEntries(idx).unregistered = true;
}

void BossBgmMgr::setDamageState(ksys::act::Actor* actor, s32 damage, bool is_large_damage,
                                bool is_dead, s32 die_type) {
    const s32 idx = findEntryIndex(actor);
    if (idx < 0)
        return;

    mEntries(idx).is_dead = is_dead;
    mEntries(idx).damage = damage;
    mEntries(idx).die_type = die_type;
    mEntries(idx).is_large_damage = is_large_damage;
}

}  // namespace uking
