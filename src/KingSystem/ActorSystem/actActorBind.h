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
