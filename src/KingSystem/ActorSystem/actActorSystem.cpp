#include "KingSystem/ActorSystem/actActorSystem.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actPlayerLink.h"

namespace ksys::act {

SEAD_SINGLETON_DISPOSER_IMPL(ActorSystem)

Actor* ActorSystem::getPlayer() const {
    return mPlayerLink ? mPlayerLink->getActor() : nullptr;
}

bool ActorSystem::getPlayer(ActorLinkConstDataAccess* accessor) {
    if (mPlayerLink)
        return mPlayerLink->acquireAccessor(accessor);
    return accessor->acquire(nullptr);
}

}  // namespace ksys::act
