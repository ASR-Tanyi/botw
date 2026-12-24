#include "Game/Actor/AI/aiMoriblinUnarmedBattle.h"
#include <random/seadGlobalRandom.h>
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/Damage/actDamageInfoMgr.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectEnemyLevel.h"

namespace uking::ai {

MoriblinUnarmedBattle::MoriblinUnarmedBattle(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

void MoriblinUnarmedBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2(0x2000000));
    decideAttackOrStandby();
    mPursuingAttackTimer.reset(0);
}

void MoriblinUnarmedBattle::leave_() {
    removeDamageCallback(mActor, &_90);
}

inline f32 MoriblinUnarmedBattle::getHorizontalDistanceToTarget() const {
    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    const sead::Vector3f target_pos = getEnemyTargetPos(mActor);
    sead::Vector3f diff = target_pos - pos;
    diff.y = 0;
    return diff.length();
}

inline bool MoriblinUnarmedBattle::isTargetPosInAttackAngle() const {
    const auto& mtx = mActor->getMtx();
    sead::Vector3f front;
    mtx.getBase(front, 2);
    sead::Vector3f dir;
    dir.e = mTargetPos_d->e;
    dir -= mtx.getTranslation();
    dir.y = 0;
    dir.normalize();
    return front.dot(dir) >= std::cos(*mAttackStartRotate_s);
}

void MoriblinUnarmedBattle::decideAttackOrStandby() {
    if (act::isDamageManagerField54_1_2_5(mActor) ||
        testRootAiFlag2(ksys::act::ai::RootAiFlag2::_0) ||
        testRootAiFlag2(ksys::act::ai::RootAiFlag2::_1)) {
        const auto* level = mActor->getParam()->getRes().mGParamList->getEnemyLevel();
        if (level && level->mIsCounterAttack.ref()) {
            changeToAttack();
            return;
        }
    } else if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor)) {
        enemy->resetAttackTimer(*mAttackIntervalIntensity_s);
    }

    const f32 distance = getHorizontalDistanceToTarget();
    const f32 max_distance =
        act::getWeaponAttackRange(mActor, *mWeaponIdx_s) + (*mBaseDist_s + *mOutDist_s);
    changeToStandby();
    if (distance >= max_distance)
        setFailed();
}

inline void MoriblinUnarmedBattle::changeToPursuitAttack() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("追撃ち攻撃", &params);
}

inline void MoriblinUnarmedBattle::updateLostTimer() {
    const f32 distance = getHorizontalDistanceToTarget();
    if (distance >=
        act::getWeaponAttackRange(mActor, *mWeaponIdx_s) + (*mBaseDist_s + *mOutDist_s)) {
        _80.update();
    } else {
        _80.reset(10);
    }
}

// NON_MATCHING: stores of the pursuit timer are not merged
void MoriblinUnarmedBattle::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("攻撃") || isCurrentChild("追撃ち攻撃")) {
            decideAttackOrStandby();
            return;
        }
        if (getCurrentChild()->isFailed()) {
            setFailed();
            return;
        }
    }

    if (isCurrentChild("待機")) {
        if (!(mPursuingAttackTimer.value <= sead::Mathf::epsilon()))
            mPursuingAttackTimer.update();

        if (isTargetFacingAwayAndReachable()) {
            mPursuingAttackTimer.reset(*mPursuingAttackInterval_s);
            changeToPursuitAttack();
            return;
        }

        updateLostTimer();
        getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");
        if (!getCurrentChild()->isChangeable())
            return;

        if (tryTakeAttackPermit())
            changeToAttack();
        else if (_80.value <= sead::Mathf::epsilon())
            setFailed();
    } else if (isCurrentChild("攻撃")) {
        getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");
    }
}

bool MoriblinUnarmedBattle::isTargetFacingAwayAndReachable() {
    auto* actor = mActor;
    const auto* level = actor ? actor->getParam()->getRes().mGParamList->getEnemyLevel() : nullptr;
    if (!level || !level->mIsBackSwiftAttack.ref() ||
        !(mPursuingAttackTimer.value <= sead::Mathf::epsilon())) {
        return false;
    }

    if (!act::isEnemyFightingMaybe(actor, false))
        return false;

    if (!act::isPosInMtxFrontConeHorizontal(getEnemyTargetPos(mActor), mActor->getMtx(),
                                            *mAttackStartRotate_s)) {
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

bool MoriblinUnarmedBattle::tryTakeAttackPermit() {
    auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
    if (!enemy || !(enemy->getAttackTimer().value <= sead::Mathf::epsilon()))
        return false;

    const sead::Vector3f target_pos = getEnemyTargetPos(mActor);
    sead::Vector3f diff = target_pos - mActor->getMtx().getTranslation();
    diff.y = 0;
    const f32 distance = diff.length();
    if (!(distance <=
          act::getWeaponAttackRange(mActor, *mWeaponIdx_s) + *mBaseDist_s + *mFarDist_s)) {
        return false;
    }
    if (!isTargetPosInAttackAngle())
        return false;
    if (!mActor || !act::isEnemyFightingMaybe(mActor, false))
        return false;

    return act::DamageInfoMgr::instance()->getEnemyNoticeLimitMgr().tryStartAttackInterval(
        mActor, sead::GlobalRandom::instance()->getS32Range(80, 96));
}

void MoriblinUnarmedBattle::changeToAttack() {
    addDamageCallback(mActor, 4, &_90);
    sead::Vector3f target_pos;
    target_pos.set(*mTargetPos_d);
    ksys::act::ai::InlineParamPack params;
    params.addVec3(target_pos, "TargetPos", -1);
    changeChild("攻撃", &params);
}

void MoriblinUnarmedBattle::changeToStandby() {
    removeDamageCallback(mActor, &_90);
    _80.reset(10);

    sead::Vector3f target_pos;
    target_pos.set(*mTargetPos_d);
    ksys::act::ai::InlineParamPack params;
    params.addVec3(target_pos, "TargetPos", -1);
    changeChild("待機", &params);
}

void MoriblinUnarmedBattle::loadParams_() {
    getStaticParam(&mFarDist_s, "FarDist");
    getStaticParam(&mOutDist_s, "OutDist");
    getStaticParam(&mBaseDist_s, "BaseDist");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mAttackIntervalIntensity_s, "AttackIntervalIntensity");
    getStaticParam(&mAttackStartRotate_s, "AttackStartRotate");
    getStaticParam(&mPursuingAttackInterval_s, "PursuingAttackInterval");
    getStaticParam(&mPursuingAttackStartAng_s, "PursuingAttackStartAng");
}

bool MoriblinUnarmedBattle::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

}  // namespace uking::ai
