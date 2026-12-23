#include "Game/Actor/AI/aiEnemyBaseArrowAttack.h"

namespace uking::ai {

EnemyBaseArrowAttack::EnemyBaseArrowAttack(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

void EnemyBaseArrowAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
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

}  // namespace uking::ai
