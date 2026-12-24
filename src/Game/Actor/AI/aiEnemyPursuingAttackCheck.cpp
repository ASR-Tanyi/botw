#include "Game/Actor/AI/aiEnemyPursuingAttackCheck.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/aiRootAi.h"

namespace uking::ai {

EnemyPursuingAttackCheck::EnemyPursuingAttackCheck(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyPursuingAttackCheck::~EnemyPursuingAttackCheck() = default;

void EnemyPursuingAttackCheck::enter_(ksys::act::ai::InlineParamPack* params) {
    mPursuingAttackTimer.reset(0.0f);
    if (testRootAiFlag2(ksys::act::ai::RootAiFlag2::_1) ||
        testRootAiFlag2(ksys::act::ai::RootAiFlag2::_0) ||
        testRootAiFlag2(ksys::act::ai::RootAiFlag2::_4)) {
        ksys::act::ai::InlineParamPack child_params;
        child_params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
        changeChild("通常戦闘", &child_params);
    } else {
        mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::_2000000);
        mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::_1000000);
        if (isTargetFacingAwayInFrontCone()) {
            changeToPursuitAttack();
        } else {
            ksys::act::ai::InlineParamPack child_params;
            child_params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
            changeChild("通常戦闘", &child_params);
        }
    }
}

void EnemyPursuingAttackCheck::leave_() {
    ksys::act::ai::Ai::leave_();
}

void EnemyPursuingAttackCheck::loadParams_() {
    getStaticParam(&mPursuingAttackInterval_s, "PursuingAttackInterval");
    getStaticParam(&mPursuingAttackIntervalRand_s, "PursuingAttackIntervalRand");
    getStaticParam(&mPursuingAttackStartAng_s, "PursuingAttackStartAng");
    getStaticParam(&mAttackAng_s, "AttackAng");
}

bool EnemyPursuingAttackCheck::isFinished() const {
    return mFlags.isOn(Flag::Finished) ||
           (isCurrentChild("通常戦闘") && getCurrentChild()->isFinished());
}

bool EnemyPursuingAttackCheck::isFailed() const {
    return mFlags.isOn(Flag::Failed) ||
           (isCurrentChild("通常戦闘") && getCurrentChild()->isFailed());
}

}  // namespace uking::ai
