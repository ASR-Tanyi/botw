#include "Game/Event/evtEventUtil.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Event/evtMetadata.h"

namespace uking::event {

bool hasActiveEvent() {
    return ksys::evt::Manager::instance()->hasActiveEvent();
}

bool isEventDemo006_0Active() {
    auto* mgr = ksys::evt::Manager::instance();
    return mgr && mgr->isActiveEvent("Demo006_0", "");
}

bool isActiveEventDemo000Or001Or002() {
    auto* mgr = ksys::evt::Manager::instance();
    return mgr && (mgr->isActiveEvent("Demo000_0", "") || mgr->isActiveEvent("Demo001_0", "") ||
                   mgr->isActiveEvent("Demo002_0", ""));
}

bool callDemo007_1(ksys::act::Actor* actor) {
    auto* mgr = ksys::evt::Manager::instance();
    if (!mgr)
        return false;

    ksys::evt::Metadata metadata("Demo007_1");
    metadata.setSkipIsStartableAirCheck(false);
    metadata.set13(false);
    ksys::evt::Manager::CallArg arg;
    arg._31 = true;
    arg.metadata = &metadata;
    arg.actor = actor;
    return mgr->callEvent(&arg);
}

}  // namespace uking::event
