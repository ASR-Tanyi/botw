#include "Game/Actor/AI/aiEnemyNoticeFearfulTarget.h"
#include "Game/Actor/AI/aiActorUtil.h"

namespace uking::ai {

EnemyNoticeFearfulTarget::EnemyNoticeFearfulTarget(const InitArg& arg) : EnemyNoticeTerror(arg) {}

EnemyNoticeFearfulTarget::~EnemyNoticeFearfulTarget() = default;

bool EnemyNoticeFearfulTarget::init_(sead::Heap* heap) {
    return EnemyNoticeTerror::init_(heap);
}

void EnemyNoticeFearfulTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyNoticeTerror::enter_(params);
}

void EnemyNoticeFearfulTarget::calc_() {
    EnemyNoticeTerror::calc_();
}

void EnemyNoticeFearfulTarget::leave_() {
    EnemyNoticeTerror::leave_();
}

bool EnemyNoticeFearfulTarget::findTerrorSource(TerrorSource* source) {
    auto& target = getEnemyTargetLinkOrEmpty(mActor);
    if (!target.hasProcInCalcState())
        return false;
    source->link = target;
    return true;
}

void EnemyNoticeFearfulTarget::loadParams_() {
    EnemyNoticeTerror::loadParams_();
}

}  // namespace uking::ai
