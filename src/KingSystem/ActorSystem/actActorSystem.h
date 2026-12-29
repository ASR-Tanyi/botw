#pragma once

#include <heap/seadDisposer.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

namespace ksys {
class MessageTransceiverBase;
}

namespace ksys::act {

class Actor;
class ActorLinkConstDataAccess;
class PlayerLink;

// TODO: incomplete
class ActorSystem {
    SEAD_SINGLETON_DISPOSER(ActorSystem)
    ActorSystem();

public:
    void onBaseProcMgrCalc();
    // 0x0000007100d5d688
    void registerActorThatLostPlacementObj(Actor* actor);

    /// Returns the transceiver that belongs to the current core.
    // 0x0000007100d5d80c
    MessageTransceiverBase& getMessageTransceiver();

    Actor* getPlayer() const;
    bool getPlayer(ActorLinkConstDataAccess* accessor);

    bool getAutoPlacementActorPos(const sead::SafeString& name, sead::Vector3f* pos) const;

    sead::Heap* getEmergencyHeap() const { return mEmergencyHeap; }
    PlayerLink* getPlayerLink() const { return mPlayerLink; }
    const sead::Vector3f& getPlayerPos() const { return mPlayerPos; }
    bool get139() const { return _139; }

private:
    u8 temp_0x20[0xc0 - 0x20];
    /* 0xc0 */ PlayerLink* mPlayerLink;
    /* 0xc8 */ u8 _c8[0xd0 - 0xc8];
    sead::Heap* mEmergencyHeap;
    sead::Vector3f mPlayerPos;
    u8 _e4[0x139 - 0xe4];
    /* 0x139 */ bool _139;
};

}  // namespace ksys::act
