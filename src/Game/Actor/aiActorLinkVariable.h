#pragma once

#include "Game/Actor/aiSharedAITreeVariable.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking {

class ActorLinkVariableBase : public AITreeVariableBase {
    SEAD_RTTI_OVERRIDE(ActorLinkVariableBase, AITreeVariableBase)
public:
    ksys::act::BaseProcLink link;
};

/// A link to an actor. The other actions of an AI tree can access it with an AITreeVariablePointer
/// variable.
class ActorLinkVariable : public ActorLinkVariableBase {
    SEAD_RTTI_OVERRIDE(ActorLinkVariable, ActorLinkVariableBase)
};
KSYS_CHECK_SIZE_NX150(ActorLinkVariable, 0x18);

}  // namespace uking
