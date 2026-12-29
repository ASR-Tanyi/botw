#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
#include <container/seadSafeArray.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace evfl {
struct ActionArg;
class ActionDoneHandler;
struct QueryArg;
}  // namespace evfl

namespace ksys::act {
class Actor;
}

namespace ksys::evt {

class EventFlow;
class ActorBase;
class ActorBindings;
class Event;
class EventResource;

/// Creates and manages the actors that take part in an event.
class ActorManager {
public:
    // FIXME: figure out what the states are.
    enum class State : s32 {
        _0 = 0,
        _1 = 1,
        _2 = 2,
        _3 = 3,
    };

    explicit ActorManager(Event* event);
    virtual ~ActorManager();

    void allocActors(ActorBindings* bindings, sead::Heap* heap, EventFlow* flow);
    /// @return whether all actors have been created.
    bool createActors(ActorBindings* bindings);
    void sub_7100DA2700(bool a1, bool a2);
    bool sub_7100DA2774(bool a1, bool a2);
    void callActorStuff();
    void sleepActors();
    void calcActors();

    ActorBase* getActorByName(const sead::SafeString& name, const sead::SafeString& sub_name);
    ActorBase* getActorByName(const sead::SafeString& name, const sead::SafeString& sub_name) const;
    ActorBase* getActorByPointer(act::Actor* actor);
    ActorBase* getActorByPointer(act::Actor* actor) const;
    /// Checks whether an actor with the specified name (or its far model) takes part in the event.
    bool hasActor(const sead::SafeString& name) const;

    /// Collects the names of the actors that need to be hidden during the event.
    /// @return the number of actors.
    s32 getVisibleOffActorNames(sead::SafeArray<sead::FixedSafeString<64>, 8>* names) const;
    void sub_7100DA34E8();
    /// @return whether all actions of all actors are finished.
    bool areActionsFinished() const;
    bool sub_7100DA3698() const;
    void sub_7100DA375C();
    void resetActionContexts();

    EventResource* getResource() const { return mResource; }
    Event* getEvent() const { return mEvent; }
    void setNoDeleteCurrentActor(bool no_delete) { mNoDeleteCurrentActor = no_delete; }
    void setResource(EventResource* resource) { mResource = resource; }

    static void actionHandler(const evfl::ActionArg& arg, evfl::ActionDoneHandler handler);
    static int queryHandler(const evfl::QueryArg& arg);

private:
    /// @return false if the name is empty.
    bool addVisibleOffActorName(sead::SafeArray<sead::FixedSafeString<64>, 8>* names,
                                const sead::SafeString& name, s32* num_names) const;

    sead::PtrArray<ActorBase> mActors;
    State mState = State::_0;
    Event* mEvent;
    EventResource* mResource = nullptr;
    bool mNoDeleteCurrentActor = false;
    void* _38 = nullptr;
    s32 mNumReinitializedActors = 0;
    s32 _44 = 0;
    sead::Vector2f _48;
    sead::Vector2f _50;
};
KSYS_CHECK_SIZE_NX150(ActorManager, 0x58);

}  // namespace ksys::evt
