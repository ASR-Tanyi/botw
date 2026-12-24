#include "Game/Actor/AI/aiEnemyBaseArrowAttack.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/Action/actionWeaponRequest.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

EnemyBaseArrowAttack::EnemyBaseArrowAttack(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

void EnemyBaseArrowAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    changeToPrepare();
}

void EnemyBaseArrowAttack::changeToPrepare() {
    action::requestWeaponPrepare(mActor, *mWeaponIdx_s);
    sead::Vector3f target_pos;
    target_pos.set(*mTargetPos_d);
    ksys::act::ai::InlineParamPack params;
    params.addVec3(target_pos, "TargetPos", -1);
    changeChild("準備", &params);
}

void EnemyBaseArrowAttack::changeToAttackChild() {
    if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor))
        enemy->resetAttackTimer(*mIntervalIntensity_s);
    sead::Vector3f target_pos;
    target_pos.set(*mTargetPos_d);
    ksys::act::ai::InlineParamPack params;
    params.addVec3(target_pos, "TargetPos", -1);
    changeChild("攻撃", &params);
}

void EnemyBaseArrowAttack::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mIntervalIntensity_s, "IntervalIntensity");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void EnemyBaseArrowAttack::calc_() {
    updateChildTargetPos();
    updateExtraMaybe();

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("リロード")) {
            changeToAttackChild();
            return;
        }
        if (isCurrentChild("攻撃")) {
            setFinished();
            return;
        }
    }

    if (isCurrentChild("準備") && getCurrentChild()->isChangeable() &&
        isEquippedWeaponPreparedMaybe(mActor, *mWeaponIdx_s)) {
        changeToReloadChild();
    }
}

bool EnemyBaseArrowAttack::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

bool EnemyBaseArrowAttack::isFinished() const {
    return mFlags.isOn(Flag::Finished) ||
           (getCurrentChild()->isFinished() && isCurrentChild("攻撃"));
}

void EnemyBaseArrowAttack::changeToReloadChild() {
    sead::Vector3f target_pos;
    target_pos.set(*mTargetPos_d);
    ksys::act::ai::InlineParamPack params;
    params.addVec3(target_pos, "TargetPos", -1);
    changeChild("リロード", &params);
}

void EnemyBaseArrowAttack::updateChildTargetPos() {
    getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
