#pragma once

#include <basis/seadTypes.h>
#include <heap/seadHeap.h>

namespace ksys::act {
class Actor;
}

namespace uking::act {

/// Scares other actors when the actor moves fast.
// TODO: incomplete
class SpeedTerrorEmitter {
public:
    SpeedTerrorEmitter();
    virtual ~SpeedTerrorEmitter();
    virtual bool init(sead::Heap* heap, ksys::act::Actor* actor);
    virtual void updateTerrorLevelAndRadius();
    virtual void finalize();
    /// @return whether the body was removed.
    virtual bool removeSensorBody();
    virtual void updateRegistration(bool x);

private:
    u8 _8[0x20 - 0x8];
};

}  // namespace uking::act
