#include "Game/Actor/AI/aiEnemyFeintBattle.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

EnemyFeintBattle::EnemyFeintBattle(const InitArg& arg) : EnemyBattle(arg) {}

EnemyFeintBattle::~EnemyFeintBattle() = default;

inline void EnemyFeintBattle::changeToFeint() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("フェイント", &params);
}

void EnemyFeintBattle::calc_() {
    auto* child = getCurrentChild();
    const bool is_prepare_done =
        (child->isFinished() || child->isFailed()) && isCurrentChild("戦闘準備");
    child = getCurrentChild();
    if (is_prepare_done) {
        if (child->isFailed())
            setFailed();
        else
            changeToFeint();
        return;
    }

    if ((child->isFinished() || child->isFailed()) && isCurrentChild("フェイント")) {
        changeToBattleAttack();
        return;
    }

    child = getCurrentChild();
    const bool is_attack_done =
        (child->isFinished() || child->isFailed()) && isCurrentChild("戦闘攻撃") && *mIsAttackEnd_s;
    if (is_attack_done) {
        if (getCurrentChild()->isFinished())
            setFinished();
        else
            setFailed();
        return;
    }

    if (getCurrentChild()->isChangeable() && isCurrentChild("戦闘準備")) {
        if (sead::DynamicCast<act::Enemy>(mActor) && canAttack())
            changeToFeint();
        return;
    }
    EnemyBattle::calc_();
}

bool EnemyFeintBattle::isFinished() const {
    if (*mIsAttackEnd_s && getCurrentChild()->isFinished() && isCurrentChild("戦闘攻撃"))
        return true;
    return mFlags.isOn(Flag::Finished);
}

bool EnemyFeintBattle::isFailed() const {
    if (*mIsAttackEnd_s && getCurrentChild()->isFailed() && isCurrentChild("戦闘攻撃"))
        return true;
    return mFlags.isOn(Flag::Failed);
}

void EnemyFeintBattle::loadParams_() {
    EnemyBattle::loadParams_();
    getStaticParam(&mIsAttackEnd_s, "IsAttackEnd");
}

}  // namespace uking::ai
