#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Byaml/Byaml.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace ksys::evt {

class ActorBinding;
class EventResource;

/// An event flow that is loaded in advance.
class EventFlow {
public:
    enum class State : s32 {
        /// Not loaded.
        _0 = 0,
        /// Loading resources.
        _1 = 1,
        /// Creating actors.
        _2 = 2,
        /// Ready.
        _3 = 3,
        /// Being used by an event.
        _4 = 4,
        /// Unloading.
        _5 = 5,
    };

    EventFlow();

    void init(sead::Heap* heap, const sead::SafeString& event_name,
              const sead::SafeString& entry_point, const al::ByamlIter& iter);
    void calc(bool x);

    void setState4();
    void setState3();

    bool isUnloaded() const;
    /// Gets the actor that has been created for an actor binding.
    act::Actor* getActor(const ActorBinding* binding) const;
    void unload(bool x);
    void clear();
    bool loadEventResource(bool x);

    EventResource* getResource() const { return mResource; }
    State getState() const { return mState; }
    const sead::SafeString& getEventName() const { return mEventName; }
    const sead::SafeString& getEntryPointName() const { return mEntryPointName; }
    bool isUnloading() const { return mUnloadTimer >= 0; }
    void setRefCount(s32 count) { mRefCount = count; }
    void incrementRefCount() { ++mRefCount; }
    bool is120() const { return _120; }
    void set120(bool value) { _120 = value; }

    /// The event flow that is currently being updated.
    static EventFlow* sCurrentEventFlow;

private:
    struct ActorInfo {
        act::BaseProcLink link;
        act::BaseProcHandle handle;
        const ActorBinding* binding = nullptr;
        bool requested = false;
    };
    KSYS_CHECK_SIZE_NX150(ActorInfo, 0x30);

    void allocActorInfos();
    /// @return whether all actors have been created.
    bool createActors(bool x);

    void setState(State state) {
        mState = state;
        mStateFrame = 0;
    }

    EventResource* mResource;
    State mState = State::_0;
    s32 mStateFrame;
    sead::FixedSafeString<64> mEventName;
    sead::FixedSafeString<128> mEntryPointName;
    sead::Heap* mHeap;
    al::ByamlIter mIter;
    s32 mUnloadTimer;
    s32 mRefCount;
    bool _120;
    sead::Buffer<ActorInfo> mActorInfos;
    sead::Vector2f _138;
    sead::Vector2f _140;
};
KSYS_CHECK_SIZE_NX150(EventFlow, 0x148);

}  // namespace ksys::evt
