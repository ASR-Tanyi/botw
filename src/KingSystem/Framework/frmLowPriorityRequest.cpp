#include "KingSystem/Framework/frmLowPriorityRequest.h"

namespace ksys::frm {

bool submitLowPriorityRequest(const LowPrioThreadMgr::Request& request) {
    auto* mgr = LowPrioThreadMgr::instance();
    return mgr && mgr->submitRequest(request);
}

void pauseLowPriorityTasks() {
    if (auto* mgr = LowPrioThreadMgr::instance())
        mgr->pauseAllTasks();
}

void resumeLowPriorityTasks() {
    if (auto* mgr = LowPrioThreadMgr::instance())
        mgr->resumeAllTasks();
}

}  // namespace ksys::frm
