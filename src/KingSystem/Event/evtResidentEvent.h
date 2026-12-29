#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/Event/evtBaseProcLinkForEvent.h"

namespace ksys::evt {

class EventFlow;

/// An event that is loaded in advance and kept in memory until it is explicitly unloaded.
class ResidentEvent {
public:
    ResidentEvent();
    ~ResidentEvent();

    void initWithName(act::Actor* actor, const sead::SafeString& event_name,
                      const sead::SafeString& entry_point_name);
    void initWithMetadata(act::Actor* actor, const Metadata& metadata);
    bool loadEvent();
    void unloadEvent();
    bool callEvent(bool x);
    static bool callEvent(CallArg* arg);
    bool sendMessageToEventMgrActor(act::Actor* actor);

private:
    BaseProcLinkForEvent mLink;
    EventFlow* mEventFlow = nullptr;
    act::Actor* mActor = nullptr;
};
KSYS_CHECK_SIZE_NX150(ResidentEvent, 0x1d0);

}  // namespace ksys::evt
