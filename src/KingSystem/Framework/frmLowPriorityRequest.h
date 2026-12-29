#pragma once

#include "KingSystem/Utils/Thread/LowPrioThreadMgr.h"

namespace ksys::frm {

// These do nothing if the thread manager has not been created.

bool submitLowPriorityRequest(const LowPrioThreadMgr::Request& request);
void pauseLowPriorityTasks();
void resumeLowPriorityTasks();

}  // namespace ksys::frm
