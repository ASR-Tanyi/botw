#include "KingSystem/Event/evtEventFlowMgr.h"
#include <thread/seadThread.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorSystem.h"
#include "KingSystem/ActorSystem/actSchedule.h"
#include "KingSystem/Event/evtEventFlow.h"
#include "KingSystem/Event/evtEventFlowActorSlot.h"
#include "KingSystem/Event/evtEventFlowSet.h"
#include "KingSystem/Event/evtInfoData.h"
#include "KingSystem/Event/evtManager.h"

namespace ksys::evt {

EventFlowMgr::EventFlowMgr(sead::Heap* heap) {
    mEventFlows.tryAllocBuffer(96, heap);
    mHeap = heap;
    mActorSlots.tryAllocBuffer(64, heap);
    mEventTagSlots.tryAllocBuffer(16, heap);
    mScheduleSets.tryAllocBuffer(4, heap);
    mQuestSets.tryAllocBuffer(8, heap);
    mEventTagSets.tryAllocBuffer(16, heap);
    mFrame = 0;
    mIsUpdating = false;
}

EventFlowMgr::~EventFlowMgr() {
    mEventFlows.freeBuffer();
    mActorSlots.freeBuffer();
    mScheduleSets.freeBuffer();
    mQuestSets.freeBuffer();
    mEventTagSlots.freeBuffer();
    mEventTagSets.freeBuffer();
}

void EventFlowMgr::calc(bool x) {
    mIsUpdating = true;
    updateSets();

    const s32 num_event_flows = mEventFlows.size();
    if (num_event_flows > 0) {
        if (x) {
            for (s32 i = 0; i < num_event_flows; ++i)
                mEventFlows[i].calc(true);
        } else {
            for (s32 i = 0; i < num_event_flows; ++i) {
                if (i % 5 == mFrame % 5)
                    mEventFlows[i].calc(false);
            }
        }
    }

    ++mFrame;
    mIsUpdating = false;
}

void EventFlowMgr::updateSets() {
    EventFlowActorSlot* loaded_slot = nullptr;
    f32 distance_to_loaded_slot = 0;

    auto* player = act::ActorSystem::instance()->getPlayer();
    if (!player)
        return;

    sead::BitFlag64 processed_slots;
    EventFlowActorSlot* closest_slot = nullptr;
    f32 closest_distance = sead::Mathf::infinity();
    for (s32 i = 0; i < mActorSlots.size(); ++i) {
        auto& slot = mActorSlots[i];
        if (!slot.isUsed())
            continue;

        sead::FixedSafeString<64> set_name;
        slot.getSetName(&set_name);

        const auto diff =
            slot.getActor()->getMtx().getTranslation() - player->getMtx().getTranslation();
        const f32 distance = sqrtf(diff.x * diff.x + diff.z * diff.z);

        if (slot.getSet()) {
            if (processed_slots.isOnBit(i))
                continue;
            addActorsToExistingSet(&processed_slots, player->getMtx().getTranslation(), set_name,
                                   &loaded_slot, &distance_to_loaded_slot, &slot);
        } else if (distance < closest_distance) {
            closest_distance = distance;
            closest_slot = &slot;
        }
        updateQuestSet(&slot);
    }

    if (closest_slot)
        updateScheduleSet(closest_slot, closest_distance, distance_to_loaded_slot, loaded_slot);

    updateEventTagSets(player->getMtx().getTranslation());

    for (s32 i = 0; i < mQuestSets.size(); ++i) {
        auto* set = mQuestSets.get(i);
        if (set->isUsed() && set->getLastUsedFrame() != mFrame)
            set->release(nullptr);
    }
    for (s32 i = 0; i < mEventTagSets.size(); ++i) {
        auto* set = mEventTagSets.get(i);
        if (set->isUsed() && set->getLastUsedFrame() != mFrame)
            set->release(nullptr);
    }
}

EventFlow* EventFlowMgr::load(const sead::SafeString& event_name,
                              const sead::SafeString& entry_point) {
    return load(event_name, entry_point, false, false, nullptr);
}

// NON_MATCHING: branching for the state check in the first loop
EventFlow* EventFlowMgr::load(const sead::SafeString& event_name,
                              const sead::SafeString& entry_point, bool x, bool a4,
                              sead::Heap* heap) {
    if (Manager::instance()->getFlags1d2f4().isOn(0x20000) && !a4)
        return nullptr;

    const auto lock = sead::makeScopedLock(mCS);

    for (s32 i = 0; i < mEventFlows.size(); ++i) {
        auto& flow = mEventFlows[i];
        if (flow.getState() == EventFlow::State::_0)
            continue;
        if (flow.getState() == EventFlow::State::_5)
            continue;
        if (flow.isUnloading())
            continue;
        if (flow.getEntryPointName() == entry_point && flow.getEventName() == event_name) {
            flow.incrementRefCount();
            return &flow;
        }
    }

    // This was probably used for debugging.
    [[maybe_unused]] const bool is_debug_event =
        event_name == "Demo103_0" || (event_name == "SDemo_D-6" && entry_point == "SDemo_D-6");

    for (s32 i = 0; i < mEventFlows.size(); ++i) {
        auto& flow = mEventFlows[i];
        if (flow.getState() != EventFlow::State::_0)
            continue;

        al::ByamlIter iter;
        if (!InfoData::instance()->getEntry(&iter, event_name, entry_point)) {
            sead::FormatFixedSafeString<96> path("EventFlow/%s.%s", event_name.cstr(), "bfevfl");
            return nullptr;
        }

        const char* mode_name = nullptr;
        const char* movie = nullptr;
        if (iter.tryGetStringByKey(&movie, "movie"))
            return nullptr;

        if (x && iter.tryGetStringByKey(&mode_name, "mode")) {
            const sead::SafeString mode = mode_name;
            if (mode == "FullPackage" || mode == "Load")
                return nullptr;
        }

        flow.init(heap ? heap : mHeap, event_name, entry_point, iter);
        if (a4)
            flow.set120(true);
        flow.incrementRefCount();
        return &flow;
    }
    return nullptr;
}

void EventFlowMgr::unload(EventFlow* flow) {
    const auto lock = sead::makeScopedLock(mCS);
    flow->unload(true);
}

EventFlow* EventFlowMgr::acquireEventFlow(const sead::SafeString& event_name,
                                          const sead::SafeString& entry_point) {
    mIsUpdating = true;
    for (s32 i = 0; i < mEventFlows.size(); ++i) {
        auto& flow = mEventFlows[i];
        if (flow.getState() != EventFlow::State::_3 && flow.getState() != EventFlow::State::_4)
            continue;

        if (flow.getEventName() == event_name && flow.getEntryPointName() == entry_point) {
            mIsUpdating = false;
            if (flow.getState() != EventFlow::State::_3)
                return nullptr;
            flow.setState4();
            return &flow;
        }
    }
    mIsUpdating = false;
    return nullptr;
}

void EventFlowMgr::unloadAll(bool clear) {
    mIsUpdating = true;

    for (s32 i = 0; i < mEventFlows.size(); ++i) {
        if (clear)
            mEventFlows[i].clear();
        else if (!mEventFlows[i].is120())
            mEventFlows[i].unload(false);
    }

    for (s32 i = 0; i < mActorSlots.size(); ++i)
        mActorSlots[i].release();
    for (s32 i = 0; i < mEventTagSlots.size(); ++i)
        mEventTagSlots[i].release();
    for (s32 i = 0; i < mScheduleSets.size(); ++i)
        mScheduleSets[i].clear(false);
    for (s32 i = 0; i < mQuestSets.size(); ++i)
        mQuestSets[i].clear(false);
    for (s32 i = 0; i < mEventTagSets.size(); ++i)
        mEventTagSets[i].clear(false);

    for (s32 i = 0; i < mEventFlows.size(); ++i) {
        auto& flow = mEventFlows[i];
        if (flow.getState() != EventFlow::State::_0 && flow.is120())
            flow.setRefCount(!clear);
    }

    mIsUpdating = false;
}

bool EventFlowMgr::areAllEventFlowsUnloaded() const {
    for (s32 i = 0; i < mEventFlows.size(); ++i) {
        const auto& flow = mEventFlows[i];
        if (!flow.is120() && !flow.isUnloaded())
            return false;
    }
    return true;
}

bool EventFlowMgr::areAllEventFlowsReady() const {
    for (s32 i = 0; i < mEventFlows.size(); ++i) {
        const auto& flow = mEventFlows[i];
        if (flow.getState() != EventFlow::State::_3 && flow.getState() != EventFlow::State::_0)
            return false;
    }
    return true;
}

// NON_MATCHING: the null assignments after the loops
EventFlowActorSlot* EventFlowMgr::registerActor(act::Actor* actor) {
    EventFlowActorSlot* slot = nullptr;
    if (actor->getSchedule()) {
        for (s32 i = 0, n = mActorSlots.size(); i < n; ++i) {
            if (!mActorSlots[i].isUsed()) {
                slot = &mActorSlots[i];
                break;
            }
        }
    } else if (actor->getName() == "EventTag") {
        for (s32 i = 0, n = mEventTagSlots.size(); i < n; ++i) {
            if (!mEventTagSlots[i].isUsed()) {
                slot = &mEventTagSlots[i];
                break;
            }
        }
    }

    if (slot)
        slot->assignToActor(actor);
    return slot;
}

void EventFlowMgr::unregisterActor(EventFlowActorSlot* slot) {
    auto* set = slot->getSet();
    if (set && set->isUsed())
        set->release(slot->getActor());
    slot->release();
}

void EventFlowMgr::addActorsToExistingSet(sead::BitFlag64* processed_slots,
                                          const sead::Vector3f& player_pos,
                                          const sead::SafeString& set_name,
                                          EventFlowActorSlot** closest_slot, f32* closest_distance,
                                          EventFlowActorSlot* slot) {
    EventFlowActorSlot* local_closest_slot = nullptr;
    f32 local_closest_distance = sead::Mathf::infinity();

    for (s32 i = 0; i < mActorSlots.size(); ++i) {
        auto& other_slot = mActorSlots[i];
        if (processed_slots->isOnBit(i))
            continue;
        if (!other_slot.isUsed())
            continue;

        sead::FixedSafeString<64> other_set_name;
        other_slot.getSetName(&other_set_name);
        if (other_set_name != set_name)
            continue;

        processed_slots->setBit(i);

        const auto diff = other_slot.getActor()->getMtx().getTranslation() - player_pos;
        const f32 distance = sqrtf(diff.x * diff.x + diff.z * diff.z);
        if (distance < local_closest_distance) {
            local_closest_distance = distance;
            local_closest_slot = &other_slot;
        }

        if (!other_slot.getSet()) {
            other_slot.setSet(slot->getSet());
            slot->getSet()->loadForActor(&other_slot);
        }
    }

    if (local_closest_slot && local_closest_distance > *closest_distance) {
        *closest_distance = local_closest_distance;
        *closest_slot = local_closest_slot;
    }
}

void EventFlowMgr::updateQuestSet(EventFlowActorSlot* slot) {
    const auto* schedule = slot->getActor()->getSchedule();
    if (!schedule || schedule->getQuestName().isEmpty())
        return;

    EventFlowSet* free_set = nullptr;
    for (s32 i = 0; i < mQuestSets.size(); ++i) {
        auto& set = mQuestSets[i];
        if (set.isUsed() && set.getName() == schedule->getQuestName()) {
            set.setLastUsedFrame(mFrame);
            return;
        }
        if (!set.isUsed())
            free_set = &set;
    }

    if (free_set) {
        free_set->init(EventFlowSet::Type::Quest, mFrame, schedule->getQuestName());
        free_set->loadForQuest();
    }
}

void EventFlowMgr::updateScheduleSet(EventFlowActorSlot* slot, f32 distance,
                                     f32 distance_to_loaded_slot, EventFlowActorSlot* loaded_slot) {
    EventFlowSet* set = nullptr;
    for (s32 i = 0; i < mScheduleSets.size(); ++i) {
        if (!mScheduleSets[i].isUsed()) {
            set = &mScheduleSets[i];
            break;
        }
    }

    if (!set && loaded_slot && distance < distance_to_loaded_slot - 3.0f) {
        // Replace the farthest set.
        set = loaded_slot->getSet();
        for (s32 i = 0; i < mActorSlots.size(); ++i) {
            auto& other_slot = mActorSlots[i];
            if (other_slot.isUsed() && other_slot.getSet() == set) {
                other_slot.setSet(nullptr);
                if (set->isUsed())
                    set->release(nullptr);
            }
        }
    }

    if (!set)
        return;

    sead::FixedSafeString<64> set_name;
    slot->getSetName(&set_name);
    set->init(EventFlowSet::Type::Schedule, mFrame, set_name);

    for (s32 i = 0; i < mActorSlots.size(); ++i) {
        auto& other_slot = mActorSlots[i];
        if (!other_slot.isUsed())
            continue;

        sead::FixedSafeString<64> other_set_name;
        other_slot.getSetName(&other_set_name);
        if (set_name == other_set_name && !other_slot.getSet()) {
            other_slot.setSet(set);
            set->loadForActor(&other_slot);
        }
    }
}

void EventFlowMgr::updateEventTagSets(const sead::Vector3f& player_pos) {
    for (s32 i = 0; i < mEventTagSlots.size(); ++i) {
        auto& slot = mEventTagSlots[i];
        if (!slot.isUsed())
            continue;

        EventFlowSet* free_set = nullptr;
        bool found = false;
        for (s32 j = 0; j < mEventTagSets.size(); ++j) {
            auto& set = mEventTagSets[j];
            if (set.isUsed() && set.getEventTag() == slot.getActor()) {
                set.setLastUsedFrame(mFrame);
                set.setDistanceToPlayer(
                    (player_pos - slot.getActor()->getMtx().getTranslation()).length());
                found = true;
                break;
            }
            if (!set.isUsed())
                free_set = &set;
        }

        if (!found && free_set) {
            free_set->init(EventFlowSet::Type::EventTag, mFrame, "EventTag");
            free_set->loadForEventTag(slot.getActor());
        }
    }
}

bool EventFlowMgr::loadEventResourceForAllEventFlows(bool x) {
    bool ret = true;
    for (s32 i = 0; i < mEventFlows.size(); ++i) {
        auto& flow = mEventFlows[i];
        if (flow.getState() != EventFlow::State::_0)
            ret &= flow.loadEventResource(x);
    }
    return ret;
}

}  // namespace ksys::evt
