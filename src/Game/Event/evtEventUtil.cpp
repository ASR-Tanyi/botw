#include "Game/Event/evtEventUtil.h"
#include "KingSystem/Event/evtManager.h"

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

}  // namespace uking::event
