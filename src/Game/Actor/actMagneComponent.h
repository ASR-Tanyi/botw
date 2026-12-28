#pragma once

#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>

namespace ksys {
class Message;
}

namespace ksys::act {
class Actor;
}

namespace uking {

/// Handles Magnesis.
// TODO: incomplete
class MagneComponent {
    SEAD_RTTI_BASE(MagneComponent)
public:
    MagneComponent();

    // FIXME: figure out the remaining return types and parameters
    virtual bool isMagneGrabbed();
    virtual void setMagneEnabled(bool enabled);
    virtual bool isMagneEnabled();
    virtual void init(ksys::act::Actor* actor);
    virtual void updateMagneGrabState();
    virtual void calcMagneGrab();
    virtual void updateMagneConnectEffectMtx();
    virtual bool isMagneGrabBlockedByContact();
    virtual void getMagneGrabPos(sead::Vector3f* pos);
    virtual void startMagneGrab();
    virtual void requestCancelMagneGrab();
    virtual void cancelMagneGrabIfTarget1();
    virtual void cancelMagneGrabIfTarget0();
    virtual void m15();
    virtual bool isPlayerStandingOnActorMaybe();
    virtual ~MagneComponent();

    // 0x00000071006e4668
    void cancelMagneGrabIfTarget();
    // 0x00000071006e7be4
    bool handleActorMessage(const ksys::Message& message);

private:
    ksys::act::Actor* mActor = nullptr;
    void* _10 = nullptr;
};

}  // namespace uking
