#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace gsys {
class Model;
}

namespace ksys::act {

class Actor;
class BaseProc;

class ActorBind {
    SEAD_RTTI_BASE(ActorBind)
public:
    ActorBind();
    virtual ~ActorBind() = default;

    virtual bool update(Actor* actor) = 0;
    virtual bool updateAfterWorldMatrix(Actor* actor) { return false; }
    // These check the physics of the other actor.
    virtual bool m6(Actor* actor);
    virtual bool m7(Actor* actor);
    virtual bool m8(Actor* actor);
    virtual void m9(Actor* actor);
    virtual void m10(const BaseProcLink& link) {}

    void acquire(BaseProc* proc) {
        mLink.acquire(proc, false);
        m10(mLink);
    }

    /// Returns null if the actor is not in the right state.
    Actor* getActor(BaseProc* other_proc);
    gsys::Model* getModel(BaseProc* other_proc);

protected:
    BaseProcLink mLink;
    bool _18 = true;
    BaseProc* mOtherProc = nullptr;
};
KSYS_CHECK_SIZE_NX150(ActorBind, 0x28);

}  // namespace ksys::act
