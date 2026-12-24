#include "Game/Actor/AI/aiMoriblinSpearBattle.h"
#include <random/seadGlobalRandom.h>
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/Damage/actDamageInfoMgr.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/aiRootAi.h"

namespace uking::ai {

MoriblinSpearBattle::MoriblinSpearBattle(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

void MoriblinSpearBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2(0x2000000));
    if ((testRootAiFlag2(ksys::act::ai::RootAiFlag2::_0) ||
         testRootAiFlag2(ksys::act::ai::RootAiFlag2::_4)) &&
        getHorizontalDistanceToTarget() <=
            act::getWeaponAttackRange(mActor, *mWeaponIdx_s) + *mNearDist_s) {
        changeToCloseRange();
    } else {
        changeToStandbyOrFail();
    }
}

void MoriblinSpearBattle::changeToCloseRange() {
    addDamageCallback(mActor, 4, &_90);
    sead::Vector3f target_pos;
    target_pos.set(*mTargetPos_d);
    ksys::act::ai::InlineParamPack params;
    params.addVec3(target_pos, "TargetPos", -1);
    changeChild("近距離", &params);
}

void MoriblinSpearBattle::changeToForcedSmallAttackChild() {
    addDamageCallback(mActor, 4, &_90);
    sead::Vector3f target_pos;
    target_pos.set(*mTargetPos_d);
    ksys::act::ai::InlineParamPack params;
    params.addVec3(target_pos, "TargetPos", -1);
    changeChild("強制小攻撃", &params);
}

void MoriblinSpearBattle::changeToMidRangeChild() {
    addDamageCallback(mActor, 4, &_90);
    sead::Vector3f target_pos;
    target_pos.set(*mTargetPos_d);
    ksys::act::ai::InlineParamPack params;
    params.addVec3(target_pos, "TargetPos", -1);
    changeChild("中距離", &params);
}

void MoriblinSpearBattle::leave_() {
    removeDamageCallback(mActor, &_90);
}

inline f32 MoriblinSpearBattle::getHorizontalDistanceToTarget() const {
    const sead::Vector3f target_pos = getEnemyTargetPos(mActor);
    sead::Vector3f diff = target_pos - mActor->getMtx().getTranslation();
    diff.y = 0;
    return diff.length();
}

inline bool MoriblinSpearBattle::isTargetPosInAttackAngle() const {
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

[[gnu::noinline]] void MoriblinSpearBattle::changeToStandbyOrFail() {
    const f32 distance = getHorizontalDistanceToTarget();
    if (distance >=
        act::getWeaponAttackRange(mActor, *mWeaponIdx_s) + (*mBaseDist_s + *mOutDist_s)) {
        setFailed();
    }
    changeToStandby();
}

inline void MoriblinSpearBattle::updateLostTimer() {
    const f32 distance = getHorizontalDistanceToTarget();
    if (distance >=
        act::getWeaponAttackRange(mActor, *mWeaponIdx_s) + (*mBaseDist_s + *mOutDist_s)) {
        _80.update();
    } else {
        _80.reset(10);
    }
}

void MoriblinSpearBattle::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("中距離") || isCurrentChild("近距離") || isCurrentChild("強制小攻撃")) {
            changeToStandbyOrFail();
            return;
        }
        if (isCurrentChild("待機") && getCurrentChild()->isFailed()) {
            setFailed();
            return;
        }
    }

    if (isCurrentChild("待機")) {
        updateLostTimer();
        getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");
        if (!getCurrentChild()->isChangeable())
            return;

        if (isTargetInAttackRangeAndAngle()) {
            changeToCloseRange();
            return;
        }

        const sead::Vector3f target_pos = getEnemyTargetPos(mActor);
        const auto pos = mActor->getMtx().getTranslation();
        const f32 dx = target_pos.x - pos.x;
        const f32 dz = target_pos.z - pos.z;
        if (sead::Mathf::sqrt(dx * dx + dz * dz) <= *mForceAttackDist_s &&
            isTargetPosInAttackAngle()) {
            changeToForcedSmallAttackChild();
            return;
        }

        if (tryTakeAttackPermit()) {
            changeToMidRangeChild();
            return;
        }
        if (_80.value <= sead::Mathf::epsilon())
            setFailed();
    } else if (isCurrentChild("中距離")) {
        getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");
    } else if (isCurrentChild("近距離")) {
        updateLostTimer();
        getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");
        if (!getCurrentChild()->isChangeable())
            return;

        const f32 distance = getHorizontalDistanceToTarget();
        if (!(distance <= act::getWeaponAttackRange(mActor, *mWeaponIdx_s) + *mBaseDist_s)) {
            changeToStandby();
            return;
        }
        if (_80.value <= sead::Mathf::epsilon())
            setFailed();
    }
}

bool MoriblinSpearBattle::isTargetInAttackRangeAndAngle() {
    const f32 distance = getHorizontalDistanceToTarget();
    if (!(distance <= act::getWeaponAttackRange(mActor, *mWeaponIdx_s) + *mNearDist_s))
        return false;
    return isTargetPosInAttackAngle();
}

bool MoriblinSpearBattle::tryTakeAttackPermit() {
    auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
    if (!enemy || !(enemy->getAttackTimer().value <= sead::Mathf::epsilon()))
        return false;

    const f32 distance = getHorizontalDistanceToTarget();
    if (!(distance <=
          act::getWeaponAttackRange(mActor, *mWeaponIdx_s) + *mBaseDist_s + *mFarDist_s)) {
        return false;
    }
    if (!isTargetPosInAttackAngle())
        return false;

    return act::DamageInfoMgr::instance()->getEnemyNoticeLimitMgr().tryStartAttackInterval(
        mActor, sead::GlobalRandom::instance()->getS32Range(80, 96));
}

void MoriblinSpearBattle::changeToStandby() {
    removeDamageCallback(mActor, &_90);
    if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor))
        enemy->resetAttackTimer(*mAttackIntervalIntensity_s);
    _80.reset(10);

    sead::Vector3f target_pos;
    target_pos.set(*mTargetPos_d);
    ksys::act::ai::InlineParamPack params;
    params.addVec3(target_pos, "TargetPos", -1);
    changeChild("待機", &params);
}

void MoriblinSpearBattle::loadParams_() {
    getStaticParam(&mFarDist_s, "FarDist");
    getStaticParam(&mOutDist_s, "OutDist");
    getStaticParam(&mNearDist_s, "NearDist");
    getStaticParam(&mBaseDist_s, "BaseDist");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mAttackIntervalIntensity_s, "AttackIntervalIntensity");
    getStaticParam(&mAttackStartRotate_s, "AttackStartRotate");
    getStaticParam(&mForceAttackDist_s, "ForceAttackDist");
}

bool MoriblinSpearBattle::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

}  // namespace uking::ai
