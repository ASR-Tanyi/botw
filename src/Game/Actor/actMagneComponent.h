#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <thread/seadAtomic.h>
#include "Game/MagneMgr.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace ksys::act {
class Actor;
}

namespace uking {

/// Handles Magnesis for an actor. The state of the actor that is currently grabbed is stored in
/// the MagneMgr.
class MagneComponent {
    SEAD_RTTI_BASE(MagneComponent)
public:
    MagneComponent();

    virtual bool isMagneGrabbed();
    virtual void setMagneEnabled(bool enabled);
    virtual bool isMagneEnabled();
    virtual void init(ksys::act::Actor* actor);
    virtual void updateMagneGrabState();
    virtual void calcMagneGrab();
    virtual void updateMagneConnectEffectMtx();
    /// Checks whether the actor cannot be moved because it is touching the player.
    virtual bool isMagneGrabBlockedByContact();
    /// @param is_center [out] Optional. Set to false if the actor has a special grab position.
    virtual void getMagneGrabPos(sead::Vector3f* pos, bool* is_center);
    virtual void startMagneGrab();
    virtual void requestCancelMagneGrab();
    virtual void cancelMagneGrabIfTarget1();
    virtual void cancelMagneGrabIfTarget0();
    virtual bool isMetal();
    virtual bool isPlayerStandingOnActorMaybe();
    virtual ~MagneComponent();

    void cancelMagneGrabIfTarget();
    bool handleActorMessage(const ksys::Message& message);

private:
    class AtomicFlags {
    public:
        bool isOn(u32 flag) const { return (mBits & flag) != 0; }
        u32 getDirect() const { return mBits; }
        void change(u32 flag, bool on) {
            if (on)
                replace(flag, flag);
            else
                replace(flag, 0);
        }

    private:
        void replace(u32 mask, u32 value) {
            sead::detail::atomicReadModifyWrite(&mBits, [=](u32 x) { return (x & ~mask) | value; });
        }

        volatile u32 mBits = 0;
    };

    enum Flag : u32 {
        Enabled = 0x1,
        /// Whether the actor has a rigid body that is made of metal.
        Metal = 0x2,
        Grabbed = 0x4,
        CatchSoundPlayed = 0x8,
        Falling = 0x10,
        _20 = 0x20,
        Highlighted = 0x80,
        BlockedByContact = 0x100,
        PlayerStandingOnActor = 0x200,
        GrabStarting = 0x400,
        // These are based on the tags of the actor.
        DirXOnly = 0x800,
        DirZOnly = 0x1000,
        DirYFree = 0x2000,
    };

    /// Checks whether the actor is the one that is grabbed according to the MagneMgr.
    bool isGrabbedActor(MagneMgr* mgr) const;

    void setFollowRatio(f32 ratio) {
        if (!isMagneGrabbed())
            return;
        auto* mgr = MagneMgr::instance();
        if (mgr && mgr->getGrabbedComponent() == this)
            mgr->getGrabState().follow_ratio = ratio;
    }

    void updateAwarenessSourceRadius();
    void endMagneGrab(MagneMgr::GrabState* state, bool play_sound);
    void updateMagneContactFlags();
    void updateMagneMarkerEffects(MagneMgr::GrabState* state);
    void updateMagneCatchSounds(MagneMgr::GrabState* state);
    void setUpGrabbedTarget();
    void applyMagneForceToRigidBody(MagneMgr::GrabState* state);
    void applyMagnesisRotationTowardPlayer(MagneMgr::GrabState* state);
    static bool isCurrentMapDungeon126();
    void killMagneMarkerEffects(MagneMgr::GrabState* state);
    void stopMagneCatchSound(MagneMgr::GrabState* state, bool play_sound);

    ksys::act::Actor* mActor = nullptr;
    AtomicFlags mFlags;
};
KSYS_CHECK_SIZE_NX150(MagneComponent, 0x18);

}  // namespace uking
