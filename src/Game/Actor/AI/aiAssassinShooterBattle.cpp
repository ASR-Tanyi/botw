#include "Game/Actor/AI/aiAssassinShooterBattle.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/Action/actionWeaponRequest.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "Game/AutoPlacement/AutoPlacementMgr.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/aiRootAi.h"

namespace uking::ai {

AssassinShooterBattle::AssassinShooterBattle(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

AssassinShooterBattle::~AssassinShooterBattle() = default;

bool AssassinShooterBattle::init_(sead::Heap* heap) {
    const s32 time = *mTiredTime_s;
    mTiredTimer.setRange(time, time * 1.2f);
    return true;
}

void AssassinShooterBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    if (!testRootAiFlag2(ksys::act::ai::RootAiFlag2::_1) &&
        !testRootAiFlag2(ksys::act::ai::RootAiFlag2::_0)) {
        setAttackTimer(calcAttackInterval());
    }
    mTiredTimer.reset();
    changeToWait();
}

void AssassinShooterBattle::leave_() {
    ksys::act::ai::Ai::leave_();
}

inline s32 AssassinShooterBattle::calcAttackInterval() {
    auto* enemy = static_cast<act::Enemy*>(mActor);
    if (!enemy)
        return -1;
    const f32 intensity = *mIntervalIntensity_s;
    return enemy->getAttackInterval().next(intensity);
}

inline void AssassinShooterBattle::setAttackTimer(s32 time) {
    if (time < 0)
        return;
    if (auto* enemy = static_cast<act::Enemy*>(mActor))
        enemy->getAttackTimer().reset(time);
}

inline void AssassinShooterBattle::changeToWait() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("待機", &params);
}

inline void AssassinShooterBattle::changeToBattleAttack() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("戦闘攻撃", &params);
}

inline void AssassinShooterBattle::changeToGiveUp() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("諦め", &params);
}

inline bool AssassinShooterBattle::isTargetOnGround() {
    sead::Vector3f ground_pos;
    ground_pos.set(getEnemyTargetPos(mActor));
    ground_pos.y += 0.1f;
    return act::rayCastGroundAlongDir(&ground_pos, ground_pos, -sead::Vector3f::ey,
                                      *mTiredGrHeight_s + 0.1f);
}

void AssassinShooterBattle::calc_() {
    auto* child = getCurrentChild();
    mTiredTimer.updateOrReset(!isTargetOnGround());

    auto* actor = mActor;
    if (!isEquippedWeaponFlag40Maybe(actor, *mWeaponIdx_s) &&
        !isEquippedWeaponPreparedMaybe(actor, *mWeaponIdx_s)) {
        action::requestWeaponPrepare(actor, *mWeaponIdx_s);
    }

    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("戦闘攻撃")) {
            setAttackTimer(calcAttackInterval());
            action::requestWeaponPrepare(actor, *mWeaponIdx_s);
        }
        if (isTargetOutOfLeashOrArea())
            changeToGiveUp();
        else
            changeToWait();
        return;
    }

    if (child->isChangeable()) {
        const bool is_waiting = isCurrentChild("待機");
        if (is_waiting && isTargetOutOfLeashOrArea()) {
            changeToGiveUp();
            return;
        }
        const bool is_attacking = isCurrentChild("戦闘攻撃");
        if (!is_attacking && shouldStartAttack()) {
            changeToBattleAttack();
            return;
        }
    }
    child->setDynamicParam(getEnemyTargetPos(actor), "TargetPos");
}

bool AssassinShooterBattle::isTargetOutOfLeashOrArea() {
    if (mTiredTimer.hasEnded())
        return true;

    if (auto* mgr = AutoPlacementMgr::instance()) {
        if (mgr->isNonAutoPlacement(mActor->getMtx().getTranslation(), true))
            return true;
        if (mgr->isNonAutoPlacement(getEnemyTargetPos(mActor), true))
            return true;
    }

    if (*mTerritoryDist_s < 0)
        return false;

    sead::Vector3f home_pos;
    mActor->getHomePos(&home_pos);
    const auto& target_pos = getEnemyTargetPos(mActor);
    const f32 dx = target_pos.x - home_pos.x;
    const f32 dz = target_pos.z - home_pos.z;
    return sead::Mathf::sqrt(dx * dx + dz * dz) > *mTerritoryDist_s;
}

bool AssassinShooterBattle::isTargetGroundedOutsideDistRange() {
    auto* actor = mActor;
    const auto target_pos = getEnemyTargetPos(actor);
    const auto pos = actor->getMtx().getTranslation();
    if (!isTargetOnGround())
        return false;

    const f32 dx = target_pos.x - pos.x;
    const f32 dz = target_pos.z - pos.z;
    const f32 sq_distance = dx * dx + dz * dz;
    if (sq_distance > sead::Mathf::square(*mWarpDistFar_s))
        return true;
    return sq_distance < sead::Mathf::square(*mWarpDistNear_s);
}

bool AssassinShooterBattle::shouldStartAttack() {
    return isTargetGroundedOutsideDistRange() || isWeaponReadyToShoot();
}

bool AssassinShooterBattle::isWeaponReadyToShoot() {
    if (!isEquippedWeaponPreparedMaybe(mActor, *mWeaponIdx_s))
        return false;
    auto* enemy = static_cast<act::Enemy*>(mActor);
    return enemy && enemy->getAttackTimer().value <= sead::Mathf::epsilon();
}

void AssassinShooterBattle::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mTiredTime_s, "TiredTime");
    getStaticParam(&mWarpDistNear_s, "WarpDistNear");
    getStaticParam(&mWarpDistFar_s, "WarpDistFar");
    getStaticParam(&mTerritoryDist_s, "TerritoryDist");
    getStaticParam(&mTiredGrHeight_s, "TiredGrHeight");
    getStaticParam(&mIntervalIntensity_s, "IntervalIntensity");
}

}  // namespace uking::ai
