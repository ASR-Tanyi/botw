#include "Game/Actor/Action/actionSetPlayerStateToUnequipAndWait.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::action {

SetPlayerStateToUnequipAndWait::SetPlayerStateToUnequipAndWait(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

SetPlayerStateToUnequipAndWait::~SetPlayerStateToUnequipAndWait() = default;

bool SetPlayerStateToUnequipAndWait::oneShot_() {
    ksys::act::ActorLinkConstDataAccess accessor;
    act::PlayerInfo::acquirePlayer(&accessor);
    return act::PlayerBase::setPlayerStateToUnequipAndWait(accessor);
}

bool SetPlayerStateToUnequipAndWait::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void SetPlayerStateToUnequipAndWait::loadParams_() {}

}  // namespace uking::action
