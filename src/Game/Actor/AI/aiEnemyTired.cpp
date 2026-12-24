#include "Game/Actor/AI/aiEnemyTired.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

EnemyTired::EnemyTired(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

void EnemyTired::enter_(ksys::act::ai::InlineParamPack* params) {
    mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::_2000000);
    mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::_1000000);
    changeChild("見まわす");
}

void EnemyTired::calc_() {
    auto* child = getCurrentChild();
    if (!child->isFinished() && !child->isFailed()) {
    } else if (!isCurrentChild("帰還")) {
        changeToReturnChild();
    } else if (isFailed()) {
        setFailed();
    } else {
        setFinished();
    }
}

void EnemyTired::loadParams_() {}

}  // namespace uking::ai
