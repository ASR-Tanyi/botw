#include "Game/Actor/AI/aiAnimalBattleAggressive.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/aiRootAi.h"

namespace uking::ai {

AnimalBattleAggressive::AnimalBattleAggressive(const InitArg& arg) : EnemyBattle(arg) {}

AnimalBattleAggressive::~AnimalBattleAggressive() = default;

bool AnimalBattleAggressive::init_(sead::Heap* heap) {
    return EnemyBattle::init_(heap);
}

void AnimalBattleAggressive::enter_(ksys::act::ai::InlineParamPack* params) {
    resetAttackIntervalTimer();
    if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor))
        enemy->getAttackTimer().rate = -1.0f;
    mForceAttackTimer.reset(*mForceAttackTimer_s);
    mCounterAttackTimer.reset(*mCounterAttackTimer_s);

    if (testRootAiFlag2(ksys::act::ai::RootAiFlag2::_0))
        changeToAfterDamage();
    else if (isTargetInAttackAngle() && isReadyToAttack())
        changeToBattleAttack();
    else
        changeToBattlePrepare();
}

void AnimalBattleAggressive::leave_() {
    EnemyBattle::leave_();
}

void AnimalBattleAggressive::calc_() {
    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    const sead::Vector3f target_pos = getEnemyTargetPos(mActor);
    const f32 dx = pos.x - target_pos.x;
    const f32 dz = pos.z - target_pos.z;
    const f32 distance = sead::Mathf::sqrt(dx * dx + dz * dz);

    if (*mAnimalEnableCounterFlag_a) {
        if (distance <= *mCounterAttackRange_s && !isCurrentChild("カウンター攻撃")) {
            mCounterAttackTimer.update();
            if (mCounterAttackTimer.value <= sead::Mathf::epsilon()) {
                changeToCounterAttack();
                return;
            }
        }
    } else {
        mCounterAttackTimer.reset(*mCounterAttackTimer_s);
    }

    if (isCurrentChild("戦闘準備") && getCurrentChild()->isChangeable() &&
        distance <= *mForceAttackRange_s) {
        sead::Vector3f dir = target_pos - pos;
        sead::Vector3f front;
        mActor->getMtx().getBase(front, 2);
        dir.normalize();
        if (front.dot(dir) > -0.5f)
            mForceAttackTimer.update();
        if (mForceAttackTimer.value <= sead::Mathf::epsilon()) {
            auto* enemy = static_cast<act::Enemy*>(mActor);
            if (enemy && s32(enemy->getAttackTimer().value) >= 2)
                setAttackTimer(1);
            mForceAttackTimer.reset(*mForceAttackTimer_s);
        }
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("ダメージ後") || isCurrentChild("カウンター攻撃")) {
            resetAttackIntervalTimer();
            if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor))
                enemy->getAttackTimer().rate = -1.0f;
            setRootAiFlag(ksys::act::ai::RootAiFlag::_0);
            changeToBattlePrepare();
            return;
        }
        if (isCurrentChild("戦闘攻撃")) {
            resetAttackIntervalTimer();
            if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor))
                enemy->getAttackTimer().rate = -1.0f;
            changeToBattlePrepare();
            return;
        }
    } else if (child->isChangeable()) {
        // Nothing to do
    }
    EnemyBattle::calc_();
}

void AnimalBattleAggressive::changeToBattlePrepare() {
    mForceAttackTimer.reset(*mForceAttackTimer_s);
    EnemyBattle::changeToBattlePrepare();
}

void AnimalBattleAggressive::changeToAfterDamage() {
    if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor))
        enemy->getAttackTimer().rate = 0;
    mCounterAttackTimer.reset(*mCounterAttackTimer_s * 0.5f);

    ksys::act::ai::InlineParamPack params;
    params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("ダメージ後", &params);
}

void AnimalBattleAggressive::changeToCounterAttack() {
    if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor))
        enemy->getAttackTimer().rate = 0;
    mCounterAttackTimer.reset(*mCounterAttackTimer_s);

    ksys::act::ai::InlineParamPack params;
    params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("カウンター攻撃", &params);
}

bool AnimalBattleAggressive::isTargetInAttackAngle() {
    if (!EnemyBattle::isTargetInAttackAngle())
        return false;
    return act::checkNavMeshLineOfSightTo(mActor, getEnemyTargetPos(mActor), nullptr, -1);
}

void AnimalBattleAggressive::loadParams_() {
    EnemyBattle::loadParams_();
    getStaticParam(&mForceAttackTimer_s, "ForceAttackTimer");
    getStaticParam(&mCounterAttackTimer_s, "CounterAttackTimer");
    getStaticParam(&mForceAttackRange_s, "ForceAttackRange");
    getStaticParam(&mCounterAttackRange_s, "CounterAttackRange");
    getAITreeVariable(&mAnimalEnableCounterFlag_a, "AnimalEnableCounterFlag");
}

}  // namespace uking::ai
