#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>

namespace sead {
class Heap;
}

namespace ksys::act {

class Actor;

/// Base class for uking::act::ActorContactCollector.
class ActorContactCollectorBase {
    SEAD_RTTI_BASE(ActorContactCollectorBase)
public:
    explicit ActorContactCollectorBase(Actor* actor) : mActor(actor) {}
    virtual ~ActorContactCollectorBase() = default;

    // FIXME: figure out the parameters
    virtual bool init(sead::Heap* heap, void* a2) = 0;
    virtual void reset() = 0;
    virtual void free() = 0;
    virtual void m7() = 0;
    virtual void update() = 0;
    virtual bool clearBodyHitsAndReturnTrue() = 0;
    virtual void clearBodyHits() = 0;

protected:
    Actor* mActor;
};

}  // namespace ksys::act
