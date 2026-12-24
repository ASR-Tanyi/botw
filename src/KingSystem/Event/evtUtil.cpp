#include "KingSystem/Event/evtUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Event/evtManager.h"

namespace ksys::evt {

act::BaseProcLink& getEventActorLink(act::Actor* actor) {
    if (actor) {
        if (auto* mgr = Manager::instance()) {
            auto* link = mgr->getBaseProcLinkForActorOrActiveLink(actor);
            if (link && link->hasProc())
                return *link;
        }
    }
    return act::getDummyBaseProcLink();
}

act::BaseProcLink& getEventActorLink(const sead::SafeString& actor_name,
                                     const sead::SafeString& unique_name) {
    if (auto* mgr = Manager::instance()) {
        if (auto* link = mgr->getBaseProcLinkFromActiveEvent(actor_name, unique_name))
            return *link;
    }
    return act::getDummyBaseProcLink();
}

bool hasActiveEvent() {
    auto* mgr = Manager::instance();
    return mgr && mgr->hasActiveEvent();
}

bool isActiveEvent(const sead::SafeString& name, const sead::SafeString& entry_point) {
    auto* mgr = Manager::instance();
    return mgr && mgr->isActiveEvent(name, entry_point);
}

}  // namespace ksys::evt
