#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Event/evtEvent.h"

namespace evfl {
struct ResAction;
struct ResQuery;
}  // namespace evfl

namespace sead {
class Heap;
}

namespace ksys::evt {

class ActionBase;
class ActorBase;
class ActorBinding;
class ActorManager;
class Query;

/// Interface for the parts of the event system that are implemented by the game.
// TODO: incomplete
class IGameEventSystem {
public:
    virtual void* makeMovieDemoState() = 0;
    virtual IEventHandler* makeEventHandler(const Event::InitArg& arg, Event* event) = 0;
    virtual ActorBase* makeActor(ActorBinding* binding, ActorManager* manager,
                                 sead::Heap* heap) = 0;
    virtual ActionBase* makeAction(const evfl::ResAction* action, ActorBase* actor,
                                   sead::Heap* heap) = 0;
    virtual Query* makeQuery(const evfl::ResQuery* query, ActorBase* actor, sead::Heap* heap) = 0;
};

}  // namespace ksys::evt
