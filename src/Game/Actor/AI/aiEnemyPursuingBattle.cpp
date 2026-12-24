#include "Game/Actor/AI/aiEnemyPursuingBattle.h"
#include <random/seadGlobalRandom.h>
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectEnemyLevel.h"

namespace uking::ai {

EnemyPursuingBattle::EnemyPursuingBattle(const InitArg& arg) : EnemyBattle(arg) {}

EnemyPursuingBattle::~EnemyPursuingBattle() = default;

void EnemyPursuingBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    const auto& name = mActor->getName();
    name.cstr();
    name.cstr();

    mPursuingAttackTimer.reset(0);
    if (testRootAiFlag2(ksys::act::ai::RootAiFlag2::_1) ||
        testRootAiFlag2(ksys::act::ai::RootAiFlag2::_0) ||
        testRootAiFlag2(ksys::act::ai::RootAiFlag2::_4)) {
        EnemyBattle::enter_(params);
        return;
    }

    mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2(0x2000000));
    mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2(0x1000000));
    resetAttackIntervalTimer();
    if (isTargetFacingAwayAndReachable())
        changeToPursuitAttack();
    else if (isTargetInAttackAngle())
        changeToBattleAttack();
    else
        changeToBattlePrepare();
}

bool EnemyPursuingBattle::isTargetFacingAwayAndReachable() {
    auto* actor = mActor;
    const auto* level = actor ? actor->getParam()->getRes().mGParamList->getEnemyLevel() : nullptr;
    if (!level || !level->mIsBackSwiftAttack.ref() ||
        !(mPursuingAttackTimer.value <= sead::Mathf::epsilon())) {
        return false;
    }

    if (!act::isEnemyFightingMaybe(actor, false))
        return false;

    if (!act::isPosInMtxFrontConeHorizontal(getEnemyTargetPos(mActor), mActor->getMtx(),
                                            *mAttackAngle_s)) {
        return false;
    }

    sead::Vector3f target_front;
    getEnemyTargetMtx(actor).getBase(target_front, 2);
    target_front.y = 0;
    target_front.normalize();

    sead::Vector3f dir;
    dir.e = getEnemyTargetPos(actor).e;
    dir -= actor->getMtx().getTranslation();
    dir.y = 0;
    dir.normalize();
    dir *= -1.0f;
    if (dir.dot(target_front) > std::cos(*mPursuingAttackStartAng_s))
        return false;

    sead::Vector3f target_pos;
    target_pos.set(getEnemyTargetPos(actor));
    auto* character = actor->getNavMeshCharacter();
    const f32 radius = character ? character->getRadius() : 0.0f;
    return act::checkNavMeshLineOfSightFromActor(actor, target_pos, nullptr, radius, 3.0f);
}

void EnemyPursuingBattle::changeToPursuitAttack() {
    const s32 rand = *mPursuingAttackIntervalRand_s;
    const f32 offset = rand * -0.5f;
    const s32 min = *mPursuingAttackInterval_s + offset;
    mPursuingAttackTimer.reset(s32(sead::GlobalRandom::instance()->getU32(rand)) + min);

    ksys::act::ai::InlineParamPack params;
    params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("追撃ち攻撃", &params);
}

void EnemyPursuingBattle::calc_() {
    auto* child = getCurrentChild();
    if ((child->isFinished() || child->isFailed()) && isCurrentChild("追撃ち攻撃")) {
        resetAttackIntervalTimer();
        changeToBattlePrepare();
        return;
    }

    if (getCurrentChild()->isChangeable() && isCurrentChild("戦闘準備") &&
        isTargetFacingAwayAndReachable()) {
        changeToPursuitAttack();
        return;
    }

    EnemyBattle::calc_();
    if (isCurrentChild("戦闘準備") && !(mPursuingAttackTimer.value <= sead::Mathf::epsilon()))
        mPursuingAttackTimer.update();
}

void EnemyPursuingBattle::loadParams_() {
    EnemyBattle::loadParams_();
    getStaticParam(&mPursuingAttackInterval_s, "PursuingAttackInterval");
    getStaticParam(&mPursuingAttackIntervalRand_s, "PursuingAttackIntervalRand");
    getStaticParam(&mPursuingAttackStartAng_s, "PursuingAttackStartAng");
}

}  // namespace uking::ai
