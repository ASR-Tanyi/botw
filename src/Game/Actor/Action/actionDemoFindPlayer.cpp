#include "Game/Actor/Action/actionDemoFindPlayer.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

DemoFindPlayer::DemoFindPlayer(const InitArg& arg) : TimeredASPlay(arg) {}

DemoFindPlayer::~DemoFindPlayer() = default;

void DemoFindPlayer::enter_(ksys::act::ai::InlineParamPack* params) {
    TimeredASPlay::enter_(params);
    ai::setEnemyTarget(mActor, act::getPlayerLink(), nullptr, nullptr);
    mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::_2000000);
}

void DemoFindPlayer::loadParams_() {
    TimeredASPlay::loadParams_();
}

}  // namespace uking::action
