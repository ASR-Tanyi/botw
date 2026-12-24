#include "Game/Actor/AI/aiEnemyBattle.h"
#include <random/seadGlobalRandom.h>
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/Damage/actDamageInfoMgr.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/Attention/actAttention.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Camera/CameraUtil.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectEnemyLevel.h"

namespace uking::ai {

inline void EnemyBattle::setAttackTimer(s32 time) {
    if (time < 0)
        return;
    if (auto* enemy = static_cast<act::Enemy*>(mActor))
        enemy->getAttackTimer().reset(time);
}

inline bool EnemyBattle::isTargetLineReachable() const {
    sead::Vector3f target_pos;
    target_pos.set(getEnemyTargetPos(mActor));
    auto* character = mActor->getNavMeshCharacter();
    const f32 radius = character ? character->getRadius() : 0.0f;
    sead::Vector3f hit_pos;
    return act::checkNavMeshLineOfSightFromActor(mActor, target_pos, &hit_pos, radius, 3.0f);
}

EnemyBattle::EnemyBattle(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

void EnemyBattle::calc_() {
    if (_88) {
        if (isSelfOrTargetAttacking()) {
            const f32 time = sead::GlobalRandom::instance()->getS32Range(10, 15);
            if (auto* enemy = static_cast<act::Enemy*>(mActor))
                enemy->getAttackTimer().reset(time);
        } else {
            _88 = false;
        }
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("戦闘準備")) {
            if (child->isFailed() || (*mIsCheckLineReachable_s && !isTargetLineReachable())) {
                setFailed();
                return;
            }
            if (shouldWaitBeforeAttack() || isTargetInLargeDamage())
                changeToBattlePrepare();
            else
                changeToBattleAttack();
        } else if (isCurrentChild("戦闘攻撃")) {
            const bool is_failed = child->isFailed();
            resetAttackIntervalTimer();
            if (is_failed || (*mIsCheckLineReachable_s && !isTargetLineReachable())) {
                setFailed();
                return;
            }
            changeToBattlePrepare();
        }
        return;
    }

    if (child->isChangeable() && isCurrentChild("戦闘準備")) {
        if (!mActor) {
            setFailed();
            return;
        }
        if (isReadyToAttack() && canAttack()) {
            changeToBattleAttack();
            return;
        }
    }

    sead::Vector3f target_pos;
    getTargetPos(&target_pos);
    child->setDynamicParam(target_pos, "TargetPos");
}

void EnemyBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    if (*mIsUpdateNoticeState_s) {
        auto& flags = mActor->getActorFlags2();
        flags.setDirect((flags.getDirect() & ~0x3000000) | 0x2000000);
    }
    _88 = testRootAiFlag2(ksys::act::ai::RootAiFlag2::_1);
    changeToInitialState(params);
}

void EnemyBattle::leave_() {
    auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
    if (enemy && enemy->getFlags().isOn(1))
        resetAttackIntervalTimer();
}

ksys::act::BaseProcLink& EnemyBattle::getTargetLink() {
    if (auto* link = getEnemyTargetLink(mActor))
        return *link;
    return ksys::act::getDummyBaseProcLink();
}

void EnemyBattle::changeToInitialState(ksys::act::ai::InlineParamPack* params) {
    if (testRootAiFlag2(ksys::act::ai::RootAiFlag2::_1)) {
        if (testRootAiFlag2(ksys::act::ai::RootAiFlag2::_3))
            setAttackTimer(*mRetFrmGrdAtkPrcTimer_s);
        else
            setAttackTimer(*mRetFrmGrdAtkTimer_s);
        if (!isTargetInLargeDamage() && !isSelfOrTargetAttacking() && isTargetInAttackAngle()) {
            changeToBattleAttack();
            return;
        }
    } else if (testRootAiFlag2(ksys::act::ai::RootAiFlag2::_0)) {
        setAttackTimer(*mRetFrmDmgAtkTimer_s);
        if (!isTargetInLargeDamage()) {
            auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
            const auto* level =
                enemy ? enemy->getParam()->getRes().mGParamList->getEnemyLevel() : nullptr;
            if ((level && level->mIsCounterAttack.ref()) || isTargetInAttackAngle()) {
                if (isReadyToAttack()) {
                    changeToBattleAttack();
                    return;
                }
            }
        }
    } else {
        resetAttackIntervalTimer();
        if (!isTargetInLargeDamage() && isTargetInAttackAngle() && isReadyToAttack()) {
            changeToBattleAttack();
            return;
        }
    }
    changeToBattlePrepare();
}

void EnemyBattle::changeToBattlePrepare() {
    ksys::act::ai::InlineParamPack params;
    sead::Vector3f target_pos;
    getTargetPos(&target_pos);
    params.addVec3(target_pos, "TargetPos", -1);
    changeChild("戦闘準備", &params);
}

void EnemyBattle::changeToBattleAttack() {
    ksys::act::ai::InlineParamPack params;
    sead::Vector3f target_pos;
    getTargetPos(&target_pos);
    params.addVec3(target_pos, "TargetPos", -1);
    setAttackParams(&params);
    changeChild("戦闘攻撃", &params);
}

bool EnemyBattle::canAttack() {
    return isTargetInAttackAngle() && tryStartGlobalNoAtkTime();
}

bool EnemyBattle::tryStartGlobalNoAtkTime() {
    const f32 base_time = *mGlobalNoAtkTime_s;
    const s32 rnd = *mGlobalNoAtkTimeRnd_s;
    const f32 random_time = rnd > 0 ? sead::GlobalRandom::instance()->getS32Range(0, rnd) : 0;
    const s32 time = base_time + random_time;
    if (time < 0)
        return true;
    if (!ksys::act::isPlayerProfile(&getTargetLink()))
        return true;
    return act::DamageInfoMgr::instance()->getEnemyNoticeLimitMgr().tryStartAttackInterval(mActor,
                                                                                           time);
}

bool EnemyBattle::isTargetInAttackAngle() {
    auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
    if (!enemy || !(enemy->getAttackTimer().value <= sead::Mathf::epsilon()))
        return false;

    auto* mgr = act::DamageInfoMgr::instance();
    if (mgr && mgr->getEnemyNoticeLimitMgr().getNumActiveEntries() >= 2) {
        auto* attention = ksys::act::Attention::instance();
        if (attention && !attention->hasLockOnTarget()) {
            sead::Vector3f pos;
            mActor->getMtx().getTranslation(pos);
            const f32 radius = *mDisplayCheckRadius_s;
            pos.y += radius;
            if (!ksys::cam::isSphereInCameraFrustum(pos, radius))
                return false;
        }
    }

    sead::Vector3f target_pos;
    getTargetPos(&target_pos);
    return act::isPosInMtxFrontConeHorizontal(target_pos, mActor->getMtx(), *mAttackAngle_s);
}

void EnemyBattle::getTargetPos(sead::Vector3f* pos) {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&getTargetLink(), &accessor);
    accessor.getActorMtx().getTranslation(*pos);
}

bool EnemyBattle::isSelfOrTargetAttacking() {
    auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
    if (!enemy)
        return false;
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&enemy->getLastAttackInfo().attacker, &accessor);
    if (accessor.sub_7100D1463C())
        return true;
    ksys::act::acquireActor(&getTargetLink(), &accessor);
    return accessor.sub_7100D1463C();
}

bool EnemyBattle::isTargetInLargeDamage() {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&getTargetLink(), &accessor);
    return act::PlayerBase::isLargeDamageActive(accessor);
}

void EnemyBattle::resetAttackIntervalTimer() {
    if (auto* enemy = static_cast<act::Enemy*>(mActor))
        enemy->resetAttackTimer(*mAttackIntervalIntensity_s);
}

void EnemyBattle::loadParams_() {
    getStaticParam(&mRetFrmGrdAtkTimer_s, "RetFrmGrdAtkTimer");
    getStaticParam(&mRetFrmGrdAtkPrcTimer_s, "RetFrmGrdAtkPrcTimer");
    getStaticParam(&mRetFrmDmgAtkTimer_s, "RetFrmDmgAtkTimer");
    getStaticParam(&mGlobalNoAtkTime_s, "GlobalNoAtkTime");
    getStaticParam(&mGlobalNoAtkTimeRnd_s, "GlobalNoAtkTimeRnd");
    getStaticParam(&mAttackAngle_s, "AttackAngle");
    getStaticParam(&mAttackIntervalIntensity_s, "AttackIntervalIntensity");
    getStaticParam(&mDisplayCheckRadius_s, "DisplayCheckRadius");
    getStaticParam(&mIsUpdateNoticeState_s, "IsUpdateNoticeState");
    getStaticParam(&mIsCheckLineReachable_s, "IsCheckLineReachable");
}

}  // namespace uking::ai
