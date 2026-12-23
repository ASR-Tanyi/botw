#include "Game/Actor/Behavior/behaviorNeckRotateToPlayer.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::behavior {

NeckRotateToPlayer::NeckRotateToPlayer(const InitArg& arg) : NeckControlBase(arg) {}

NeckRotateToPlayer::~NeckRotateToPlayer() = default;

bool NeckRotateToPlayer::init_(sead::Heap* heap) {
    return NeckControlBase::init_(heap);
}

void NeckRotateToPlayer::enter() {
    NeckControlBase::enter();
}

void NeckRotateToPlayer::calc() {
    NeckControlBase::calc();
}

void NeckRotateToPlayer::leave() {
    NeckControlBase::leave();
}

void NeckRotateToPlayer::calcLookAtPos(sead::Vector3f* pos) {
    ksys::act::ActorLinkConstDataAccess accessor;
    uking::act::PlayerInfo::acquirePlayer(&accessor);
    pos->set(accessor.getPreviousPos());
}

void NeckRotateToPlayer::loadParams() {
    NeckControlBase::loadParams();
}

}  // namespace uking::behavior
