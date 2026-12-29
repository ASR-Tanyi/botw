#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>

namespace ksys::act {

class Actor;

class IDropData {
    SEAD_RTTI_BASE(IDropData)
public:
    virtual void clearFlags() = 0;
    virtual bool isHappy() const = 0;
    virtual bool isFlag1Set() const = 0;
    virtual bool m5() const = 0;
    virtual bool getDropVelocity(const sead::SafeString& item_name, sead::Vector3f* velocity,
                                 f32* random) const = 0;
    virtual bool getDropAngVelFromBomb(f32* ang_vel, f32* random) const = 0;
    virtual bool preloadDropsMaybe(Actor* actor) = 0;
    virtual void resetPreloadActorsMaybe(Actor* actor) = 0;
    virtual void initFromActor(Actor* actor) = 0;

protected:
    /* 0x08 */ s32 _8 = 0;
};

}  // namespace ksys::act
