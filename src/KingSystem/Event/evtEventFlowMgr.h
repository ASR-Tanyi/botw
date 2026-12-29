#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace ksys::evt {

class EventFlow;
class EventFlowActorSlot;
class EventFlowSet;

/// Loads event flows in advance so that they can be started without any delay.
class EventFlowMgr {
public:
    explicit EventFlowMgr(sead::Heap* heap);
    virtual ~EventFlowMgr();

    void calc(bool x);

    /// Loads an event so that it can be started immediately.
    /// @return nullptr if the event could not be loaded.
    EventFlow* load(const sead::SafeString& event_name, const sead::SafeString& entry_point);
    /// @param x  Whether to ignore events for which the mode is "FullPackage" or "Load"
    /// @param heap  Heap to use for the event (optional)
    EventFlow* load(const sead::SafeString& event_name, const sead::SafeString& entry_point, bool x,
                    bool a4, sead::Heap* heap);
    void unload(EventFlow* flow);
    EventFlow* acquireEventFlow(const sead::SafeString& event_name,
                                const sead::SafeString& entry_point);

    bool areAllEventFlowsReady() const;
    bool loadEventResourceForAllEventFlows(bool x);
    bool areAllEventFlowsUnloaded() const;
    void unloadAll(bool clear);

    EventFlowActorSlot* registerActor(act::Actor* actor);
    void unregisterActor(EventFlowActorSlot* slot);

private:
    void updateSets();
    void addActorsToExistingSet(sead::BitFlag64* processed_slots, const sead::Vector3f& player_pos,
                                const sead::SafeString& set_name, EventFlowActorSlot** closest_slot,
                                f32* closest_distance, EventFlowActorSlot* slot);
    void updateQuestSet(EventFlowActorSlot* slot);
    void updateScheduleSet(EventFlowActorSlot* slot, f32 distance, f32 distance_to_loaded_slot,
                           EventFlowActorSlot* loaded_slot);
    void updateEventTagSets(const sead::Vector3f& player_pos);

    sead::Buffer<EventFlow> mEventFlows;
    sead::Heap* mHeap;
    s32 mFrame;
    /// Actors that have a schedule.
    sead::Buffer<EventFlowActorSlot> mActorSlots;
    sead::Buffer<EventFlowActorSlot> mEventTagSlots;
    sead::Buffer<EventFlowSet> mScheduleSets;
    sead::Buffer<EventFlowSet> mQuestSets;
    sead::Buffer<EventFlowSet> mEventTagSets;
    sead::CriticalSection mCS;
    bool mIsUpdating;
};
KSYS_CHECK_SIZE_NX150(EventFlowMgr, 0xc0);

}  // namespace ksys::evt
