#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace ksys::evt {

class EventFlowSet;

/// Keeps track of an actor for which events should be loaded in advance.
class EventFlowActorSlot {
public:
    EventFlowActorSlot();
    ~EventFlowActorSlot();

    void assignToActor(act::Actor* actor);
    /// Gets the name of the event flow set that should be used for the actor.
    void getSetName(sead::BufferedSafeString* name) const;
    void release();
    void setSet(EventFlowSet* set);

    act::Actor* getActor() const { return mActor; }
    EventFlowSet* getSet() const { return mSet; }
    bool isUsed() const { return mIsUsed; }
    /// Whether the unique name of the actor is part of the entry point names.
    bool isAppendUniqueNameToEntryPointName() const { return mAppendUniqueNameToEntryPointName; }

private:
    act::Actor* mActor = nullptr;
    EventFlowSet* mSet = nullptr;
    bool mIsUsed = false;
    bool mAppendUniqueNameToEntryPointName = false;
};
KSYS_CHECK_SIZE_NX150(EventFlowActorSlot, 0x18);

}  // namespace ksys::evt
