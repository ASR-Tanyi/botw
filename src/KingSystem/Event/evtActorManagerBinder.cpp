#include "KingSystem/Event/evtActorManagerBinder.h"
#include "KingSystem/Event/evtActor.h"
#include "KingSystem/Event/evtActorManager.h"

namespace ksys::evt {

void EventActorBinder::bind(evfl::ActorBinding* evfl_binding, const evfl::ResActor* evfl_actor) {
    auto* actor = mManager->getActorByName(evfl_actor->name.Get()->data(),
                                           evfl_actor->secondary_name.Get()->data());
    evfl_binding->SetUserData(actor);
    evfl_binding->SetInitialized(true);
}

void EventActionBinder::bind(evfl::ActorBinding::Action* evfl_binding,
                             const evfl::ResAction* evfl_action, const evfl::ResActor* evfl_actor,
                             ActorBase* actor) {
    auto* action = actor->getAction(evfl_action);
    evfl_binding->handler = ActorManager::actionHandler;
    evfl_binding->user_data = action;
}

void EventQueryBinder::bind(evfl::ActorBinding::Query* evfl_binding,
                            const evfl::ResQuery* evfl_query, const evfl::ResActor* evfl_actor,
                            ActorBase* actor) {
    auto* query = actor->getQuery(evfl_query);
    evfl_binding->handler = ActorManager::queryHandler;
    evfl_binding->user_data = query;
}

}  // namespace ksys::evt
