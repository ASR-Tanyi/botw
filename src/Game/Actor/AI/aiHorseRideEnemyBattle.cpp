#include "Game/Actor/AI/aiHorseRideEnemyBattle.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

HorseRideEnemyBattle::HorseRideEnemyBattle(const InitArg& arg) : EnemyBattle(arg) {}

HorseRideEnemyBattle::~HorseRideEnemyBattle() = default;

bool HorseRideEnemyBattle::init_(sead::Heap* heap) {
    return EnemyBattle::init_(heap);
}

void HorseRideEnemyBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyBattle::enter_(params);
}

void HorseRideEnemyBattle::leave_() {
    EnemyBattle::leave_();
}

inline void HorseRideEnemyBattle::changeToAttackWait() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("攻撃待機", &params);
}

void HorseRideEnemyBattle::calc_() {
    auto* child = getCurrentChild();
    bool is_done = child->isFinished();
    if (!is_done)
        is_done = child->isFailed();
    if (is_done) {
        if (child->isFailed()) {
            setFailed();
            return;
        }
        if (isCurrentChild("戦闘準備")) {
            if (canAttack())
                changeToBattleAttack();
            else
                changeToAttackWait();
            return;
        }
        if (isCurrentChild("攻撃待機")) {
            changeToBattleAttack();
            return;
        }
        if (isCurrentChild("戦闘攻撃")) {
            resetAttackIntervalTimer();
            changeToBattlePrepare();
            return;
        }
    } else if (child->isChangeable()) {
        if (isCurrentChild("戦闘準備")) {
            auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
            if (!enemy || enemy->getAttackTimer().value <= sead::Mathf::epsilon())
                changeToAttackWait();
        }
        if (!isCurrentChild("戦闘攻撃") && canAttack()) {
            changeToBattleAttack();
            return;
        }
    }
    child->setDynamicParam(getEnemyTargetPos(mActor), "TargetPos");
}

bool HorseRideEnemyBattle::isTargetInAttackAngle() {
    const auto& target_pos = getEnemyTargetPos(mActor);
    const f32 distance = (target_pos - mActor->getMtx().getTranslation()).length();
    if (!(distance <= *mAttackRadius_s + act::getWeaponAttackRange(mActor, *mWeaponIdx_s)))
        return false;
    return EnemyBattle::isTargetInAttackAngle();
}

void HorseRideEnemyBattle::loadParams_() {
    EnemyBattle::loadParams_();
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mAttackRadius_s, "AttackRadius");
}

}  // namespace uking::ai
