#include "Game/Actor/Action/actionReserveParashawlStart.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::action {

ReserveParashawlStart::ReserveParashawlStart(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ReserveParashawlStart::~ReserveParashawlStart() = default;

bool ReserveParashawlStart::oneShot_() {
    bool reserved;
    {
        ksys::act::ActorLinkConstDataAccess accessor;
        act::PlayerInfo::acquirePlayer(&accessor);
        reserved = act::PlayerBase::reserveParashawlStart(accessor);
    }
    return !reserved;
}

bool ReserveParashawlStart::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ReserveParashawlStart::loadParams_() {}

}  // namespace uking::action
