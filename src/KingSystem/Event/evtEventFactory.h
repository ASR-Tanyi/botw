#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/Event/evtEvent.h"

namespace al {
class ByamlIter;
}

namespace sead {
class Heap;
}

namespace ksys::evt {

/// Creates events depending on what is written in the event info.
class EventFactory {
public:
    /// @param info  Event info entry (optional)
    Event* createEvent(sead::Heap* heap, const al::ByamlIter* info, const Event::InitArg& arg);
    Event* createEvent(sead::Heap* heap, const sead::SafeString& event_name,
                       const sead::SafeString& entry_point, const Event::InitArg& arg);
};

}  // namespace ksys::evt
