#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>

namespace sead {
class Heap;
}

namespace ksys::act {

class Actor;

/// Base class for uking::act::ActorAtk.
class ActorAtkBase {
    SEAD_RTTI_BASE(ActorAtkBase)
public:
    explicit ActorAtkBase(Actor* actor) : mActor(actor) {}
    virtual ~ActorAtkBase() = default;

    // FIXME: figure out the remaining names
    virtual bool init(sead::Heap* heap) = 0;
    virtual void resetMaybe() = 0;
    virtual void free() = 0;
    virtual void updateTgtBodyLayerByASHoldEvent() = 0;
    virtual void m8() = 0;
    virtual void collectAttackHits() = 0;
    virtual bool hasSensorAttackInfo() = 0;
    virtual bool hasAttackInfo() = 0;

protected:
    Actor* mActor;
};

}  // namespace ksys::act
