#include "Game/Sound/sndBattleTensionMgr.h"
#include <mutex>
#include "KingSystem/ActorSystem/actActor.h"

namespace uking {

void BattleTensionMgr::addActor(ksys::act::Actor* actor) {
    std::lock_guard<ksys::util::SpinLock> lock(mLock);

    s32 free_idx = -1;
    for (u32 i = 0; i < u32(mEntries.size()); ++i) {
        if (mEntries(i).link.hasProcById(actor)) {
            mEntries(i).released = false;
            return;
        }
        if (free_idx < 0 && !mEntries(i).link.hasProc())
            free_idx = i;
    }

    if (free_idx < 0)
        return;

    auto& entry = mEntries[free_idx];
    entry.reset();
    entry.link.acquire(actor, false);
}

void BattleTensionMgr::releaseActor(ksys::act::Actor* actor) {
    std::lock_guard<ksys::util::SpinLock> lock(mLock);

    for (u32 i = 0; i < u32(mEntries.size()); ++i) {
        if (mEntries(i).link.hasProcById(actor)) {
            mEntries(i).released = true;
            mEntries(i).release_timer = 10.0;
            break;
        }
    }
}

}  // namespace uking
