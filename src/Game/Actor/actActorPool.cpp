#include "Game/Actor/actActorPool.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/System/Timer.h"

namespace uking::act {

void updateActorPoolEntry(ActorPoolEntry* entry) {
    switch (entry->state) {
    case ActorPoolEntry::State::WaitingForSleep: {
        ksys::act::ActorLinkConstDataAccess actor;
        ksys::act::acquireActor(&entry->link, &actor);
        if (actor.isStateSleep()) {
            actor.setProperties(entry->mtx, nullptr, nullptr, nullptr, false, 0, -1);
            entry->state = ActorPoolEntry::State::Placed;
        }
        break;
    }
    case ActorPoolEntry::State::Placed:
        if (entry->timer > 0) {
            ksys::Timer::update(&entry->timer, -1.0f);
            if (entry->timer <= 0)
                resetActorPoolEntry(entry);
        }
        break;
    default:
        break;
    }
}

void resetActorPoolEntry(ActorPoolEntry* entry) {
    entry->timer = 0;
    entry->state = ActorPoolEntry::State::Free;
}

bool createActorPool(ActorPool* pool, sead::Heap* heap, const char* actor_name, s32 num) {
    pool->tryAllocBuffer(num, heap);
    if (!pool->isBufferReady())
        return false;

    bool ok = true;
    auto* entry = pool->getBufferPtr();
    for (s32 i = 0; i != pool->size(); ++i, ++entry) {
        if (!ok)
            continue;
        ksys::act::InstParamPack params;
        auto* actor = ksys::act::ActorCreator::instance()->createActor(
            actor_name, ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(), &params, true,
            false);
        if (actor) {
            entry->link.acquire(actor, false);
            entry->state = ActorPoolEntry::State::Free;
            ok = true;
        } else {
            ok = false;
        }
    }
    return ok;
}

void deleteActorPool(ActorPool* pool) {
    if (pool->isBufferReady()) {
        pool->freeBuffer();
        return;
    }

    // This looks like a bug: there are no entries if there is no buffer.
    auto* entry = pool->getBufferPtr();
    for (s32 i = 0; i != pool->size(); ++i, ++entry) {
        ksys::act::ActorLinkConstDataAccess actor;
        ksys::act::acquireActor(&entry->link, &actor);
        actor.deleteLater(ksys::act::BaseProc::DeleteReason(0));
    }
}

void updateActorPool(ActorPool* pool) {
    auto* entry = pool->getBufferPtr();
    for (s32 i = 0; i != pool->size(); ++i, ++entry)
        updateActorPoolEntry(entry);
}

static void placeEntry(ActorPoolEntry* entry, const sead::Matrix34f& mtx, s32 time) {
    entry->state = ActorPoolEntry::State::WaitingForSleep;
    if (entry->link.hasProcInCalcState()) {
        ksys::act::ActorLinkConstDataAccess actor;
        ksys::act::acquireActor(&entry->link, &actor);
        actor.sleep(ksys::act::BaseProc::SleepWakeReason(0));
    }
    entry->mtx = mtx;
    entry->timer = time;
}

// NON_MATCHING: branch layout and the order of two assignments
s32 placeActorPoolEntryAtMtx(ActorPool* pool, const sead::Matrix34f& mtx, s32 time) {
    s32 oldest_idx = -1;
    s32 placed_idx = -1;
    ActorPoolEntry* oldest = nullptr;
    const f32 x = mtx(0, 3);
    const f32 z = mtx(2, 3);

    auto* entry = pool->getBufferPtr();
    for (s32 i = 0; i != pool->size(); ++i, ++entry) {
        if (entry->state != ActorPoolEntry::State::Free) {
            f32 distance;
            {
                ksys::act::ActorLinkConstDataAccess actor;
                ksys::act::acquireActor(&entry->link, &actor);
                const auto& actor_mtx = actor.getActorMtx();
                const f32 dx = actor_mtx(0, 3) - x;
                const f32 dz = actor_mtx(2, 3) - z;
                distance = sead::Mathf::sqrt(dx * dx + dz * dz);
            }
            if (distance < 5.0f) {
                entry->timer = time;
                return i;
            }
        }

        if (placed_idx < 0) {
            if (entry->state == ActorPoolEntry::State::Free) {
                placeEntry(entry, mtx, time);
                placed_idx = i;
            } else if (!oldest || oldest->timer > entry->timer) {
                oldest_idx = i;
                oldest = entry;
            }
        }
    }

    if (placed_idx < 0 && oldest) {
        oldest->timer = 0;
        placeEntry(oldest, mtx, time);
        placed_idx = oldest_idx;
    }
    return placed_idx;
}

}  // namespace uking::act
