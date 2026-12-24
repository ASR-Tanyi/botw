#include "Game/Actor/actDynamicActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::act {

bool DynamicActor::isFlagA69Set(const ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* actor = sead::DynamicCast<DynamicActor>(accessor.getActor());
    return actor && actor->_a69;
}

}  // namespace uking::act
