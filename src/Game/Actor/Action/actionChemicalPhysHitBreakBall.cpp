#include "Game/Actor/Action/actionChemicalPhysHitBreakBall.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actAttackInfo.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

ChemicalPhysHitBreakBall::ChemicalPhysHitBreakBall(const InitArg& arg) : ChemicalPhysBall(arg) {}

ChemicalPhysHitBreakBall::~ChemicalPhysHitBreakBall() = default;

bool ChemicalPhysHitBreakBall::shouldDelete() {
    auto* actor = mActor;
    if (!actor)
        return false;
    if (act::hasAttackInfo(actor) || act::isBgGroundHit(actor, false) ||
        act::hasSteepContact(actor, false) || actor->get68f()) {
        return true;
    }
    return ChemicalPhysBall::shouldDelete();
}

}  // namespace uking::action
