#include "Game/Actor/AI/aiEnemyNoticeFearfulLastAttacker.h"
#include "Game/Actor/actEnemy.h"

namespace uking::ai {

EnemyNoticeFearfulLastAttacker::EnemyNoticeFearfulLastAttacker(const InitArg& arg)
    : EnemyNoticeTerror(arg) {}

EnemyNoticeFearfulLastAttacker::~EnemyNoticeFearfulLastAttacker() = default;

bool EnemyNoticeFearfulLastAttacker::init_(sead::Heap* heap) {
    return EnemyNoticeTerror::init_(heap);
}

void EnemyNoticeFearfulLastAttacker::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyNoticeTerror::enter_(params);
}

void EnemyNoticeFearfulLastAttacker::calc_() {
    EnemyNoticeTerror::calc_();
}

void EnemyNoticeFearfulLastAttacker::leave_() {
    EnemyNoticeTerror::leave_();
}

bool EnemyNoticeFearfulLastAttacker::findTerrorSource(TerrorSource* source) {
    source->reset();
    auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
    if (!enemy)
        return false;
    auto& attacker = enemy->getLastAttackInfo().attacker;
    if (!attacker.hasProcInCalcState())
        return false;
    source->link = attacker;
    source->flags.set(TerrorSource::Flag::Valid);
    return true;
}

void EnemyNoticeFearfulLastAttacker::loadParams_() {
    EnemyNoticeTerror::loadParams_();
}

}  // namespace uking::ai
