#include "Game/Actor/AI/aiEnemySkyArrowAttack.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

EnemySkyArrowAttack::EnemySkyArrowAttack(const InitArg& arg) : EnemyBaseArrowAttack(arg) {}

EnemySkyArrowAttack::~EnemySkyArrowAttack() = default;

bool EnemySkyArrowAttack::init_(sead::Heap* heap) {
    return EnemyBaseArrowAttack::init_(heap);
}

void EnemySkyArrowAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyBaseArrowAttack::enter_(params);
}

void EnemySkyArrowAttack::calc_() {
    EnemyBaseArrowAttack::calc_();
}

void EnemySkyArrowAttack::leave_() {
    EnemyBaseArrowAttack::leave_();
}

void EnemySkyArrowAttack::changeToReloadChild() {
    EnemyBaseArrowAttack::changeToReloadChild();
}

void EnemySkyArrowAttack::changeToAttackChild() {
    if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor))
        enemy->resetAttackTimer(*mIntervalIntensity_s);
    sead::Vector3f target_pos;
    target_pos.set(*mTargetPos_d);
    target_pos.y += 100.0f;
    ksys::act::ai::InlineParamPack params;
    params.addVec3(target_pos, "TargetPos", -1);
    params.addActor(getEnemyTargetLinkOrEmpty(mActor), "TargetActor", -1);
    changeChild("攻撃", &params);
}

void EnemySkyArrowAttack::loadParams_() {
    EnemyBaseArrowAttack::loadParams_();
}

}  // namespace uking::ai
