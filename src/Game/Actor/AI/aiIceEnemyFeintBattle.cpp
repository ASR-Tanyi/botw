#include "Game/Actor/AI/aiIceEnemyFeintBattle.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

IceEnemyFeintBattle::IceEnemyFeintBattle(const InitArg& arg) : EnemyFeintBattle(arg) {}

IceEnemyFeintBattle::~IceEnemyFeintBattle() = default;

static bool isFrozenMaybe(ksys::act::BaseProcLink* link) {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);
    if (!accessor.hasProc())
        return false;
    return accessor.getChemicalState(-1) == 1;
}

void IceEnemyFeintBattle::calc_() {
    auto* child = getCurrentChild();
    const bool is_attack_done =
        (child->isFinished() || child->isFailed()) && isCurrentChild("追撃ち攻撃");
    if (is_attack_done) {
        if (getCurrentChild()->isFailed()) {
            setFailed();
        } else {
            resetAttackIntervalTimer();
            changeToBattlePrepare();
        }
        return;
    }

    if (getCurrentChild()->isChangeable() && isCurrentChild("戦闘準備")) {
        auto* link = getEnemyTargetLink(mActor);
        if (link && isFrozenMaybe(link) && tryStartGlobalNoAtkTime()) {
            ksys::act::ai::InlineParamPack params;
            params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
            changeChild("追撃ち攻撃", &params);
            return;
        }
    }
    EnemyFeintBattle::calc_();
}

void IceEnemyFeintBattle::loadParams_() {
    EnemyFeintBattle::loadParams_();
}

}  // namespace uking::ai
