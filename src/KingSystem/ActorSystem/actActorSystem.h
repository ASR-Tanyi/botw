#pragma once

#include <heap/seadDisposer.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

namespace ksys::act {

class Actor;
class ActorLinkConstDataAccess;

// TODO: incomplete
class ActorSystem {
    SEAD_SINGLETON_DISPOSER(ActorSystem)
    ActorSystem();

public:
    void onBaseProcMgrCalc();

    bool getPlayer(ActorLinkConstDataAccess* accessor);

    bool getAutoPlacementActorPos(const sead::SafeString& name, sead::Vector3f* pos) const;

    sead::Heap* getEmergencyHeap() const { return mEmergencyHeap; }
    Actor* getC0() const { return _c0; }
    const sead::Vector3f& getPlayerPos() const { return mPlayerPos; }

private:
    u8 temp_0x20[0xc0 - 0x20];
    /* 0xc0 */ Actor* _c0;
    /* 0xc8 */ u8 _c8[0xd0 - 0xc8];
    sead::Heap* mEmergencyHeap;
    sead::Vector3f mPlayerPos;
};

}  // namespace ksys::act
