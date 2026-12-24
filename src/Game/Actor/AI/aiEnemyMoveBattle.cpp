#include "Game/Actor/AI/aiEnemyMoveBattle.h"
#include "Game/Actor/AI/aiActorUtil.h"

namespace uking::ai {

EnemyMoveBattle::EnemyMoveBattle(const InitArg& arg) : EnemyBattle(arg) {}

EnemyMoveBattle::~EnemyMoveBattle() = default;

void EnemyMoveBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyBattle::enter_(params);
    changeToBattlePrepare();
}

void EnemyMoveBattle::leave_() {
    EnemyBattle::leave_();
    clearBoneControlLookAt(mActor);
}

void EnemyMoveBattle::loadParams_() {
    EnemyBattle::loadParams_();
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mLimitMoveTime_s, "LimitMoveTime");
    getStaticParam(&mMoveDist_s, "MoveDist");
}

bool EnemyMoveBattle::isFinished() const {
    return mFlags.isOn(Flag::Finished) ||
           (getCurrentChild()->isFinished() && isCurrentChild("戦闘攻撃"));
}

}  // namespace uking::ai
