#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace al {
class ByamlIter;
}

namespace ksys::act {
class Actor;
}

namespace ksys::evt {

class EventFlow;
class EventFlowActorSlot;

/// A set of event flows that are loaded in advance because they can be started by an actor or a
/// quest.
class EventFlowSet {
public:
    enum class Type : s32 {
        /// Events in the AI schedule of an actor.
        Schedule = 0,
        /// Events in the AI schedules of a quest.
        Quest = 1,
        /// The event of an EventTag.
        EventTag = 2,
        Invalid = 3,
    };

    EventFlowSet();

    void init(Type type, s32 frame, const sead::SafeString& name);
    void clear(bool x);
    void loadForActor(EventFlowActorSlot* slot);
    void loadForQuest();
    void loadForEventTag(act::Actor* actor);
    void release(act::Actor* actor);

    const sead::SafeString& getName() const { return mName; }
    bool isUsed() const { return !mName.isEmpty(); }
    s32 getLastUsedFrame() const { return mLastUsedFrame; }
    void setLastUsedFrame(s32 frame) { mLastUsedFrame = frame; }
    act::Actor* getEventTag() const { return mEventTag; }
    void setDistanceToPlayer(f32 distance) { mDistanceToPlayer = distance; }

private:
    void loadTimeline(const al::ByamlIter& timeline, act::Actor* actor, const char* unique_name);
    void addEventFlow(EventFlow* flow) { mEventFlows[mNumEventFlows++] = flow; }

    sead::FixedSafeString<64> mName;
    s32 mRefCount = 0;
    sead::SafeArray<EventFlow*, 32> mEventFlows;
    s32 mNumEventFlows = 0;
    Type mType;
    s32 mLastUsedFrame = 0;
    act::Actor* mEventTag = nullptr;
    f32 mDistanceToPlayer = 0;
    sead::Vector2f _17c;
    sead::Vector2f _184;
};
KSYS_CHECK_SIZE_NX150(EventFlowSet, 0x190);

}  // namespace ksys::evt
