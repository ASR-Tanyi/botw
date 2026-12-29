#pragma once

#include <evfl/ResActor.h>

namespace ksys::evt {

class ActorBase;
class ActorManager;

/// Base class for the binders that are used to connect event flows with the actors of an event.
class ActorManagerBinder {
public:
    explicit ActorManagerBinder(ActorManager* manager) : mManager(manager) {}
    virtual ~ActorManagerBinder() = default;
    ActorManagerBinder(const ActorManagerBinder&) = default;
    ActorManagerBinder& operator=(const ActorManagerBinder&) = default;

protected:
    ActorManager* mManager;
};

class EventActorBinder : public ActorManagerBinder {
public:
    using ActorManagerBinder::ActorManagerBinder;
    void bind(evfl::ActorBinding* evfl_binding, const evfl::ResActor* evfl_actor);
};

class EventActionBinder : public ActorManagerBinder {
public:
    using ActorManagerBinder::ActorManagerBinder;
    void bind(evfl::ActorBinding::Action* evfl_binding, const evfl::ResAction* evfl_action,
              const evfl::ResActor* evfl_actor, ActorBase* actor);
};

class EventQueryBinder : public ActorManagerBinder {
public:
    using ActorManagerBinder::ActorManagerBinder;
    void bind(evfl::ActorBinding::Query* evfl_binding, const evfl::ResQuery* evfl_query,
              const evfl::ResActor* evfl_actor, ActorBase* actor);
};

}  // namespace ksys::evt
