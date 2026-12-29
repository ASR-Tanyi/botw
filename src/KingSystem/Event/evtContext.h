#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadPtrArray.h>
#include <container/seadSafeArray.h>
#include <math/seadMatrix.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Event/evtBaseProcLinkForEvent.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace ksys::evt {

class ActorBase;
class ActorManager;
class Event;
class EventFlow;

/// Plays an event and its child events.
class Context {
public:
    Context(sead::Heap* heap, const BaseProcLinkForEvent& link);
    virtual ~Context();

    /// Loads the child events of the current event.
    void loadChildrenEvents();
    /// @return whether all events are finished.
    // 0x0000007100db9500
    bool calc();
    void cancel(bool x);
    s32 findEvent(const sead::SafeString& event_name, const sead::SafeString& entry_point) const;
    void updateStatus();
    void setFlag4();
    void setActorBeingDeleted();
    ActorBase* getActorByPointer(act::Actor* actor) const;
    ActorBase* getActorByName(const sead::SafeString& name,
                              const sead::SafeString& unique_name) const;
    void sub_7100DBA274();
    bool shouldHideActor(act::Actor* actor);
    void setNoDeleteCurrentActor(bool no_delete);
    sead::SafeString getEventName() const;
    sead::SafeString getEntryPointName() const;
    bool loadResources(bool x);

    BaseProcLinkForEvent& getLink() { return mLink; }
    const BaseProcLinkForEvent& getLink() const { return mLink; }
    s32 getCurrentEventIdx() const { return mEventIndices[mEventIndexIdx]; }
    Event* getCurrentEvent() const { return mEvents.at(getCurrentEventIdx()); }
    Event* getCurrentEventUnchecked() const { return mEvents.unsafeAt(getCurrentEventIdx()); }

private:
    struct ChildEvent {
        EventFlow* flow = nullptr;
        bool _8 = false;
    };

    sead::PtrArray<Event> mEvents;
    BaseProcLinkForEvent mLink;
    s32 _1d8;
    sead::Heap* mHeap;
    sead::SafeArray<s8, 8> mEventIndices;
    s32 mEventIndexIdx;
    bool mIsCancelled;
    bool _1f5;
    bool mHasActor;
    bool _1f7;
    bool _1f8;
    bool mIsActorBeingDeleted;
    void* _200;
    sead::Matrix34f mActorMtx;
    s32 _238;
    sead::Buffer<ChildEvent> mChildEvents;
};
KSYS_CHECK_SIZE_NX150(Context, 0x250);

}  // namespace ksys::evt
