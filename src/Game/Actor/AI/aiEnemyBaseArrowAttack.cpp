#include "Game/Actor/AI/aiEnemyBaseArrowAttack.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

EnemyBaseArrowAttack::EnemyBaseArrowAttack(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

void EnemyBaseArrowAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    changeToPrepare();
}

void EnemyBaseArrowAttack::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mIntervalIntensity_s, "IntervalIntensity");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void EnemyBaseArrowAttack::calc_() {
    ksys::act::ai::Ai::calc_();
}

bool EnemyBaseArrowAttack::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

bool EnemyBaseArrowAttack::isFinished() const {
    return mFlags.isOn(Flag::Finished) ||
           (getCurrentChild()->isFinished() && isCurrentChild("攻撃"));
}

void EnemyBaseArrowAttack::changeToReloadChild() {
    const sead::Vector3f pos = *mTargetPos_d;
    ksys::act::ai::InlineParamPack params;
    params.addVec3(pos, "TargetPos", -1);
    changeChild("リロード", &params);
}

void EnemyBaseArrowAttack::updateChildTargetPos() {
    getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
