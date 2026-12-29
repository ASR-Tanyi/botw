#include "KingSystem/Event/evtEventFlowMgr.h"
#include <thread/seadThread.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Event/evtEventFlow.h"

namespace ksys::evt {

EventFlow* EventFlowMgr::load(const sead::SafeString& event_name,
                              const sead::SafeString& entry_point) {
    return load(event_name, entry_point, false, false, nullptr);
}

void EventFlowMgr::unload(EventFlow* flow) {
    const auto lock = sead::makeScopedLock(mCS);
    flow->unload(true);
}

bool EventFlowMgr::areAllEventFlowsReady() const {
    for (s32 i = 0; i < mEventFlows.size(); ++i) {
        const auto& flow = mEventFlows[i];
        if (flow.getState() != EventFlow::State::_3 && flow.getState() != EventFlow::State::_0)
            return false;
    }
    return true;
}

// NON_MATCHING: the null assignments after the loops
EventFlowMgr::Struct3A* EventFlowMgr::findFreeStruct3A(act::Actor* actor) {
    Struct3A* entry = nullptr;
    if (actor->getSchedule()) {
        for (s32 i = 0, n = _28.size(); i < n; ++i) {
            if (!_28[i].mIsUsed) {
                entry = &_28[i];
                break;
            }
        }
    } else if (actor->getName() == "EventTag") {
        for (s32 i = 0, n = _38.size(); i < n; ++i) {
            if (!_38[i].mIsUsed) {
                entry = &_38[i];
                break;
            }
        }
    }

    if (entry)
        entry->assignToActor(actor);
    return entry;
}

bool EventFlowMgr::loadEventResourceForAllEventFlows(bool x) {
    bool ret = true;
    for (s32 i = 0; i < mEventFlows.size(); ++i) {
        auto& flow = mEventFlows[i];
        if (flow.getState() != EventFlow::State::_0)
            ret &= flow.loadEventResource(x);
    }
    return ret;
}

}  // namespace ksys::evt
