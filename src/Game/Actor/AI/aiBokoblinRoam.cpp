#include "Game/Actor/AI/aiBokoblinRoam.h"
#include <random/seadGlobalRandom.h>
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/Resource/Actor/resResourceDamageParam.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

BokoblinRoam::BokoblinRoam(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

void BokoblinRoam::enter_(ksys::act::ai::InlineParamPack* params) {
    _dc = false;
    _dd = false;
    resetFreeTimer();
    const s32 min = *mMoveIntervalMin_s;
    const s32 max = *mMoveIntervalMax_s;
    _c4.reset(sead::GlobalRandom::instance()->getS32Range(min, max));
    const s32 time = *mSpAttackServiceTime_s;
    mSpAttackServiceTimer.setRange(time, time);
    mSpAttackServiceTimer.reset();
    changeChild("待機");
}

inline void BokoblinRoam::resetFreeTimer() {
    const s32 min = *mFreeIntervalMin_s;
    const s32 max = *mFreeIntervalMax_s;
    _d0.reset(sead::GlobalRandom::instance()->getS32Range(min, max));
}

bool BokoblinRoam::isPlayerBehindWithinRange() const {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&act::getPlayerLink(), &accessor);
    sead::Vector3f dir =
        accessor.getActorMtx().getTranslation() - mActor->getMtx().getTranslation();
    dir.y = 0;
    const f32 distance = dir.normalize();
    if (distance > *mSpAttackServiceDist_s)
        return false;
    const auto front = mActor->getMtx().getBase(2);
    return dir.dot(-front) >= std::cos(*mSpAttackServiceAngle_s);
}

void BokoblinRoam::changeToSearch() {
    resetFreeTimer();
    changeChild("索敵");
}

// NON_MATCHING: stores are merged
void BokoblinRoam::updateMoveTimer() {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&act::getPlayerLink(), &accessor);
    if (act::PlayerBase::getSpAttackTarget(accessor).hasProcById(mActor)) {
        const f32 time = *mNoSpAttackMoveTime_s;
        if (_c4.value < time) {
            _c4.value = time;
            _c4.previous_value = time;
        }
    } else {
        _c4.update();
    }
}

BokoblinRoam::MoveResult BokoblinRoam::changeToMove(bool force) {
    _dc = false;
    const s32 min = *mMoveIntervalMin_s;
    const s32 max = *mMoveIntervalMax_s;
    _c4.reset(sead::GlobalRandom::instance()->getS32Range(min, max));

    sead::Vector3f pos = mActor->getMtx().getBase(2);
    ksys::util::rotateY(&pos, sead::GlobalRandom::instance()->getF32Range(
                                  sead::Mathf::deg2rad(-25), sead::Mathf::deg2rad(25)));
    pos *= sead::GlobalRandom::instance()->getF32Range(*mTargetDistMin_s, *mTargetDistMax_s);
    pos.setAdd(mActor->getMtx().getTranslation(), pos);

    if (!force) {
        if (!act::checkNavMeshLineOfSightInDir(mActor, pos, nullptr, -1, -1, -1))
            return MoveResult::Blocked;
        const sead::Vector3f central_pos = *mCentralPos_d;
        sead::Vector3f home_dir = central_pos - mActor->getMtx().getTranslation();
        const f32 distance = home_dir.normalize();
        if (distance > *mTerritory_s * 2.0f / 3.0f &&
            !(home_dir.dot(mActor->getMtx().getBase(2)) >=
              sead::Mathf::cos(sead::Mathf::deg2rad(60)))) {
            return MoveResult::TooFarFromHome;
        }
    }

    ksys::act::ai::InlineParamPack params;
    params.addVec3(pos, "TargetPos", -1);
    changeChild("移動", &params);
    return MoveResult::Moved;
}

bool BokoblinRoam::isObstacleAhead() const {
    if (*mTurnCheckDist_s < 0)
        return false;
    if (*mTurnCheckHeight_s < 0)
        return false;

    sead::Vector3f dir;
    mActor->getMtx().getBase(dir, 2);
    dir.normalize();
    sead::Vector3f from;
    mActor->getMtx().getTranslation(from);
    sead::Vector3f to = from + dir * *mTurnCheckDist_s;
    from.y += *mTurnCheckHeight_s;
    to.y += *mTurnCheckHeight_s;
    return act::rayCastGround(from, to, 0.5f, nullptr, nullptr, nullptr);
}

void BokoblinRoam::changeToTurn() {
    resetFreeTimer();
    _dd = true;
    ksys::act::ai::InlineParamPack params;
    const auto front = mActor->getMtx().getBase(2);
    params.addVec3(mActor->getMtx().getTranslation() - front, "TargetPos", -1);
    changeChild("回転", &params);
}

void BokoblinRoam::changeToIdlePastime() {
    resetFreeTimer();
    _dd = false;
    ksys::act::ai::InlineParamPack params;
    sead::Vector3f pos = mActor->getMtx().getBase(2);
    pos += mActor->getMtx().getTranslation();
    params.addVec3(pos, "TargetPos", -1);
    changeChild("暇つぶし", &params);
}

bool BokoblinRoam::isChangeable() const {
    return ksys::act::ai::Ai::isChangeable() || isCurrentChild("索敵") ||
           isCurrentChild("暇つぶし");
}

// NON_MATCHING: instruction order
void BokoblinRoam::changeToRotate(bool towards_home) {
    resetFreeTimer();
    _dd = true;

    ksys::act::ai::InlineParamPack params;
    sead::Vector3f pos;
    if (towards_home) {
        const sead::Vector3f central_pos = *mCentralPos_d;
        pos.setSub(central_pos, mActor->getMtx().getTranslation());
        const f32 distance = sead::Mathf::sqrt(pos.x * pos.x + pos.z * pos.z);
        if (sead::Mathf::equalsEpsilon(distance, 0))
            mActor->getMtx().getBase(pos, 2);

        const sead::Vector3f front = mActor->getMtx().getBase(2);
        sead::Vector3f axis;
        f32 angle;
        ksys::util::calcRotationAxisAndAngle(&axis, &angle, front, pos, sead::Vector3f::ey);
        if (angle > sead::Mathf::deg2rad(45)) {
            ksys::util::rotateY(&pos, sead::GlobalRandom::instance()->getF32Range(
                                          sead::Mathf::deg2rad(-30), sead::Mathf::deg2rad(30)));
        } else {
            pos = front;
            const f32 sign = axis.y > 0 ? 1.0f : -1.0f;
            ksys::util::rotateY(
                &pos, sign * sead::GlobalRandom::instance()->getF32Range(sead::Mathf::deg2rad(25),
                                                                         sead::Mathf::deg2rad(45)));
        }
        pos.setAdd(mActor->getMtx().getTranslation(), pos);
    } else {
        mActor->getMtx().getBase(pos, 2);
        const f32 sign = s32(sead::GlobalRandom::instance()->getU32() & 2) - 1;
        ksys::util::rotateY(&pos, sign * sead::GlobalRandom::instance()->getF32Range(
                                             sead::Mathf::deg2rad(25), sead::Mathf::deg2rad(45)));
        const sead::Vector3f from = mActor->getMtx().getTranslation();
        const sead::Vector3f to = from + pos * 5.0f;
        if (act::rayCastGround(from, to, 0.5f, nullptr, nullptr, nullptr))
            pos = -pos;
        pos.setAdd(mActor->getMtx().getTranslation(), pos);
    }

    params.addVec3(pos, "TargetPos", -1);
    changeChild("回転", &params);
}

inline void BokoblinRoam::delayMove() {
    if (_c4.value < *mNoMoveTime_s) {
        _dc = true;
        _c4.reset(*mNoMoveTime_s);
    }
}

inline bool BokoblinRoam::isCurrentChildDone() const {
    auto* child = getCurrentChild();
    return child->isFinished() || child->isFailed();
}

inline bool BokoblinRoam::shouldFleeFromFire() const {
    auto* chemical = mActor->getChemicalStuff();
    if (!chemical || !chemical->isFlag40Set())
        return false;
    auto* damage_param = mActor->getParam()->getRes().mDamageParam;
    return damage_param && damage_param->mBurnable.ref();
}

inline void BokoblinRoam::changeToIdlePastimeOrSearch() {
    if (s32(sead::GlobalRandom::instance()->getU32(100)) < *mFreePer_s) {
        changeToIdlePastime();
    } else {
        _dd = false;
        changeToSearch();
    }
}

inline bool BokoblinRoam::isObstacleInFront() const {
    const sead::Vector3f from = mActor->getMtx().getTranslation();
    const sead::Vector3f offset = mActor->getMtx().getBase(2) * 5.0f;
    return act::rayCastGround(from, from + offset, 0.5f, nullptr, nullptr, nullptr);
}

// NON_MATCHING: is_waiting_for_attack is evaluated later, code placement
void BokoblinRoam::calc_() {
    const bool is_player_behind = mSpAttackServiceTimer.updateOrReset(isPlayerBehindWithinRange());
    const bool is_waiting_for_attack = !mSpAttackServiceTimer.hasEnded();

    if (isCurrentChild("回転")) {
        delayMove();
        if (isCurrentChildDone())
            changeToSearch();
    } else if (isCurrentChild("暇つぶし")) {
        updateMoveTimer();
        delayMove();
        if (isCurrentChildDone())
            changeChild("待機");
    } else if (isCurrentChild("索敵")) {
        delayMove();
        if (isCurrentChildDone()) {
            resetFreeTimer();
            changeChild("待機");
        }
    } else if (isCurrentChild("移動")) {
        if (isCurrentChildDone()) {
            auto* chemical = mActor->getChemicalStuff();
            if (chemical && chemical->isFlag40Set())
                changeToMove(true);
            else
                changeToSearch();
        } else if (getCurrentChild()->isChangeable() && isObstacleAhead()) {
            changeToTurn();
        }
    } else {
        updateMoveTimer();
        if (!_dc)
            _d0.update();

        const bool can_move = _c4.hasEnded();
        const bool should_flee = shouldFleeFromFire();
        const bool should_stay = is_player_behind && is_waiting_for_attack;
        if (can_move || should_flee) {
            const auto result = changeToMove(false);
            if (result == MoveResult::Moved)
                return;
            if (should_flee) {
                changeToRotate(result == MoveResult::TooFarFromHome);
            } else if (should_stay) {
                _c4.reset(*mNoMoveTime_s);
            } else {
                changeToRotate(result == MoveResult::TooFarFromHome);
            }
        } else if (_d0.hasEnded()) {
            const sead::Vector3f central_pos = *mCentralPos_d;
            sead::Vector3f home_dir = central_pos - mActor->getMtx().getTranslation();
            const f32 distance = home_dir.normalize();
            if (_dd || should_stay) {
                changeToIdlePastimeOrSearch();
            } else if (distance > *mTerritory_s * 2.0f / 3.0f &&
                       !(home_dir.dot(mActor->getMtx().getBase(2)) >=
                         sead::Mathf::cos(sead::Mathf::deg2rad(60)))) {
                changeToRotate(true);
            } else if (sead::GlobalRandom::instance()->getU32(100) < 20 || isObstacleInFront()) {
                changeToRotate(false);
            } else {
                changeToIdlePastimeOrSearch();
            }
        }
    }
}

void BokoblinRoam::loadParams_() {
    getStaticParam(&mFreeIntervalMin_s, "FreeIntervalMin");
    getStaticParam(&mFreeIntervalMax_s, "FreeIntervalMax");
    getStaticParam(&mFreePer_s, "FreePer");
    getStaticParam(&mMoveIntervalMin_s, "MoveIntervalMin");
    getStaticParam(&mMoveIntervalMax_s, "MoveIntervalMax");
    getStaticParam(&mNoMoveTime_s, "NoMoveTime");
    getStaticParam(&mSpAttackServiceTime_s, "SpAttackServiceTime");
    getStaticParam(&mNoSpAttackMoveTime_s, "NoSpAttackMoveTime");
    getStaticParam(&mTerritory_s, "Territory");
    getStaticParam(&mTargetDistMin_s, "TargetDistMin");
    getStaticParam(&mTargetDistMax_s, "TargetDistMax");
    getStaticParam(&mSpAttackServiceDist_s, "SpAttackServiceDist");
    getStaticParam(&mSpAttackServiceAngle_s, "SpAttackServiceAngle");
    getDynamicParam(&mCentralPos_d, "CentralPos");
    getStaticParam(&mTurnCheckDist_s, "TurnCheckDist");
    getStaticParam(&mTurnCheckHeight_s, "TurnCheckHeight");
}

}  // namespace uking::ai
