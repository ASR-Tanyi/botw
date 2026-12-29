#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>

namespace ksys::act {
class Actor;
}

namespace uking {

/// Manages cog wheels that turn each other.
// TODO: incomplete
class GearMgr {
    SEAD_SINGLETON_DISPOSER(GearMgr)
    GearMgr();
    virtual ~GearMgr();

public:
    // 0x00000071006690b8
    bool isActorRegistered(ksys::act::Actor* actor) const;
    // 0x00000071006692f0
    void registerActor(ksys::act::Actor* actor, bool join_system_group);
    // 0x00000071006694b4
    void unregisterActor(ksys::act::Actor* actor);
    // 0x000000710066956c
    void requestRegisterActor(ksys::act::Actor* actor, bool join_system_group);
    // 0x00000071006695dc
    void cancelRegisterRequest(ksys::act::Actor* actor);
    // 0x00000071006698b0
    void setStopped(bool stopped);
};

}  // namespace uking
