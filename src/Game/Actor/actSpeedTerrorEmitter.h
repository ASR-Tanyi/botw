#pragma once

#include <basis/seadTypes.h>
#include <heap/seadHeap.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
class AITerror;
}  // namespace ksys::act

namespace uking::act {

/// Scares other actors when the actor moves fast.
class SpeedTerrorEmitter {
public:
    SpeedTerrorEmitter();
    virtual ~SpeedTerrorEmitter();
    virtual bool init(sead::Heap* heap, ksys::act::Actor* actor);
    virtual void updateTerrorLevelAndRadius();
    virtual void finalize();
    /// @return whether the body was removed.
    virtual bool removeSensorBody();
    /// @param force Whether to scare other actors even if the actor is slow.
    virtual void updateRegistration(bool force);

    void setSpeedTerrorLevelHuge();
    void setSpeedTerrorLevel();
    void updateSpeedTerrorLevelAndRadius(bool unused);
    void unregister();
    void updateRadius(bool use_offset);
    void setPos(const sead::Vector3f& pos);
    f32 getSensorRadius() const;

private:
    void updateLevelAndRadius();

    /* 0x08 */ ksys::act::Actor* mActor = nullptr;
    /* 0x10 */ ksys::act::AITerror* mTerror = nullptr;
    /* 0x18 */ f32 mSlowTimer = 0;
    /* 0x1c */ sead::BitFlag8 mFlags;
};
KSYS_CHECK_SIZE_NX150(SpeedTerrorEmitter, 0x20);

}  // namespace uking::act
