#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace ksys::map {

/// Preloads the actors that another actor is going to need (e.g. the items that it drops).
// TODO: incomplete
class ActorPreLoadMgr {
    SEAD_SINGLETON_DISPOSER(ActorPreLoadMgr)
    ActorPreLoadMgr();
    virtual ~ActorPreLoadMgr();

public:
    struct Entry {
        act::Actor* actor;
        sead::SafeArray<sead::SafeString, 16> names;
        s16 num_names;
        bool _10a;
    };
    KSYS_CHECK_SIZE_NX150(Entry, 0x110);

    // 0x0000007100d58de4
    Entry* addEntryMaybe(act::Actor* actor);
    // 0x0000007100d58f28
    void removeEntryMaybe(act::Actor* actor);
    // 0x0000007100d5903c
    void preloadActorMaybe(Entry* entry, const sead::SafeString& name);
};

}  // namespace ksys::map
