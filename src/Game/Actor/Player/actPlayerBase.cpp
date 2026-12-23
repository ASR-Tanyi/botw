#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::act {

bool PlayerInfo::acquirePlayer(ksys::act::ActorLinkConstDataAccess* accessor) {
    auto* info = instance();
    if (!info)
        return false;
    ksys::act::acquireActor(&info->getPlayerLink(), accessor);
    return accessor->hasProc();
}

bool hasPlayerProc() {
    auto* info = PlayerInfo::instance();
    if (!info)
        return false;
    return info->getPlayerLink().hasProc();
}

}  // namespace uking::act
