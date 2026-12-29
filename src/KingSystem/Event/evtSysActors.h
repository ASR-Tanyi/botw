#pragma once

#include <container/seadSafeArray.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace ksys::evt {

/// Holds actors that are always loaded because they are used by a lot of events.
class EventSysActors {
public:
    EventSysActors();

    void loadEventSystemActors(sead::Heap* heap);
    /// @return whether all actors have been created.
    bool finishedLoading();

    /// @return the EventSystemActor of the current core.
    act::Actor* getEventSystemActor();

    /// @return whether there are preloaded actors with the specified name.
    bool hasActor(const sead::SafeString& name) const;
    /// Takes one of the preloaded actors that are not in use.
    /// @return nullptr if there is no such actor or if all of them are being used.
    act::Actor* acquireActor(const sead::SafeString& name);
    void releaseActor(act::Actor* actor);

private:
    struct ActorHandle {
        /// @return whether the actor has been created.
        bool isReady() const { return link.hasProc(); }
        void ready();

        act::BaseProcLink link;
        act::BaseProcHandle handle;
        bool _20 = false;
        bool is_used = false;
    };
    KSYS_CHECK_SIZE_NX150(ActorHandle, 0x28);

    struct ActorPool {
        sead::SafeArray<ActorHandle, 4> actors;
        sead::SafeString name;
    };
    KSYS_CHECK_SIZE_NX150(ActorPool, 0xb0);

    /// One actor for each core.
    sead::SafeArray<ActorHandle, 3> mEventSystemActors;
    sead::SafeArray<ActorPool, 3> mPools;
};
KSYS_CHECK_SIZE_NX150(EventSysActors, 0x288);

}  // namespace ksys::evt
