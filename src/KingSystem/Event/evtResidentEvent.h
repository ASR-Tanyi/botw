#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Event/evtMetadata.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}  // namespace ksys::act

namespace ksys::evt {

class Event;

// TODO: incomplete
class BaseProcLinkForEvent {
public:
    BaseProcLinkForEvent();
    virtual ~BaseProcLinkForEvent();

private:
    bool _8;
    act::BaseProcLink mLink;
    Metadata mMetadata;
    u16 _178;
    void* _180;
    bool _188;
    s32 _18c[12];
    bool _1bc;
};
KSYS_CHECK_SIZE_NX150(BaseProcLinkForEvent, 0x1c0);

/// An event that is loaded in advance and kept in memory until it is explicitly unloaded.
class ResidentEvent : public BaseProcLinkForEvent {
public:
    ResidentEvent();
    ~ResidentEvent() override;

    void initWithName(act::Actor* actor, const sead::SafeString& event_name,
                      const sead::SafeString& entry_point_name);
    void loadEvent();
    void unloadEvent();
    void sendMessageToEventMgrActor(act::Actor* actor);

private:
    Event* mEvent = nullptr;
    act::Actor* mActor = nullptr;
};
KSYS_CHECK_SIZE_NX150(ResidentEvent, 0x1d0);

}  // namespace ksys::evt
