#include "Game/Actor/AI/aiEnemyRangeKeepMove.h"
#include <cmath>
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSensor.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Resource/Actor/resResourceDamageParam.h"

namespace uking::ai {

static f32 getTargetDistance(ksys::act::Actor* actor) {
    const auto& target_pos = getEnemyTargetPos(actor);
    sead::Vector3f a = actor->getMtx().getTranslation();
    sead::Vector3f b = target_pos;
    a.y = 0;
    b.y = 0;
    return (b - a).length();
}

EnemyRangeKeepMove::EnemyRangeKeepMove(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyRangeKeepMove::~EnemyRangeKeepMove() = default;

bool EnemyRangeKeepMove::init_(sead::Heap* heap) {
    if (*mPosVibrateFrame_s > 0) {
        if (!mRefPosVibrateChecker.acquire(heap, mRefPosVibrateCheckerForAI_a))
            return false;
        mRefPosVibrateChecker->setMemoryStep(3.0f);
        mRefPosVibrateChecker->setCheckFrame(*mPosVibrateFrame_s);
    }

    if (*mRotVelVibrateFrame_s > 0) {
        if (!mRefVelRotVibrateChecker.acquire(heap, mRefVelRotVibrateCheckerforAI_a))
            return false;
        mRefVelRotVibrateChecker->init(3.0f, *mRotVelVibrateFrame_s);
    }

    return true;
}

void EnemyRangeKeepMove::enter_(ksys::act::ai::InlineParamPack* params) {
    mIsAvoidingHeatSource = false;
    mLeaveTimer.setRange(*mLeaveTimerMin_s, *mLeaveTimerMin_s);
    mBackTimer.setRange(sead::Mathi::min(*mBackTimeMin_s, *mBackTimeMax_s),
                        sead::Mathi::max(*mBackTimeMin_s, *mBackTimeMax_s));
    mStandbyTimer.setRange(10, 30);
    mLeaveTimer.reset();
    mBackTimer.reset();
    mStandbyTimer.reset();
    resetVibrateCheckers();
    mIsWaitingForTargetMove = false;

    if (isTargetTooFar()) {
        changeToBattleWalk();
        return;
    }

    if (!shouldBackAway()) {
        const s8 direction = calcSideMoveDirection();
        if (direction != cSideMoveDirRetreat) {
            if (direction != 0)
                changeToSideMove(direction);
            else
                changeToBattleStandby();
            return;
        }
        mIsAvoidingHeatSource = true;
    }
    changeToBattleBackAway();
}

void EnemyRangeKeepMove::resetVibrateCheckers() {
    if (mRefPosVibrateChecker.isValid())
        mRefPosVibrateChecker->reset();
    if (mRefVelRotVibrateChecker.isValid())
        mRefVelRotVibrateChecker->reset();
}

void EnemyRangeKeepMove::changeToBattleWalk() {
    onChangeToBattleWalk();

    ksys::act::ai::InlineParamPack params;
    params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("戦闘歩行", &params);
}

bool EnemyRangeKeepMove::shouldBackAway() {
    return isTargetTooClose() && !isBackAwayBlocked();
}

void EnemyRangeKeepMove::changeToBattleBackAway() {
    onChangeToBattleBackAway();
    mBackTimer.reset();

    ksys::act::ai::InlineParamPack params;
    params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("戦闘後ずさり", &params);
}

// NON_MATCHING: the first size check uses a different condition (<= 0 rather than < 1)
s8 EnemyRangeKeepMove::calcSideMoveDirection() {
    if (*mSpaceAngle_s <= 0)
        return 0;

    f32 angle = 0;
    auto* actor = mActor;
    const sead::Vector3f pos = actor->getMtx().getTranslation();
    act::getActorGravity(actor);

    const auto& enemy_target_pos = getEnemyTargetPos(actor);
    const sead::Vector3f target_pos = enemy_target_pos;
    sead::Vector3f dir = enemy_target_pos;
    dir -= pos;
    dir.y = 0;
    const f32 distance = dir.normalize();

    f32 heat_source_angle = 0;
    auto* chemical = actor->getChemicalStuff();
    if (chemical) {
        auto* damage_param = mActor->getParam()->getRes().mDamageParam;
        if (damage_param && damage_param->mBurnable.ref() && chemical->getHeatSource()) {
            sead::Matrix34f mtx;
            mtx.setTranslation(chemical->getHeatSource()->getPosition());
            updateSideMoveAngle(&angle, 6.0f, dir, distance, mtx, true);
            heat_source_angle = angle;
        }
    }

    auto* awareness = actor->getAwareness();
    for (s32 i = 0; i < 5; ++i) {
        auto* sensor = awareness->getSensor(ksys::act::AwarenessSensorType::Terror);
        if (!sensor || sensor->getSources().size() <= i)
            break;
        auto* source = sensor->getSources().get(i);
        if (!source)
            break;
        updateSideMoveAngle(&angle, 4.0f, dir, distance, source->mtx, false);
    }

    for (s32 i = 0; i < 10; ++i) {
        if (awareness->getSources().size() <= i)
            break;
        auto* source = awareness->getSources().get(i);
        if (!source)
            break;
        if (ksys::act::isEnemyProfile(source->source.getActorLink()))
            updateSideMoveAngle(&angle, 2.0f, dir, distance, source->mtx, false);
    }

    if (!sead::Mathf::equalsEpsilon(heat_source_angle, 0) && heat_source_angle * angle < 0)
        return cSideMoveDirRetreat;

    if (sead::Mathf::abs(angle) < 0.7f)
        return 0;

    const s8 direction = angle > 0 ? -1 : 1;
    sead::Vector3f side_pos = target_pos;
    side_pos -= pos;
    side_pos = {-side_pos.z, 0, side_pos.x};
    side_pos.normalize();
    side_pos *= direction;
    side_pos *= *mSpaceDist_s;
    side_pos += pos;
    return act::checkNavMeshLineOfSightInDir(actor, side_pos, nullptr, -1.0f, -1.0f, -1) ?
               direction :
               0;
}

void EnemyRangeKeepMove::changeToSideMove(s8 direction) {
    resetVibrateCheckers();
    onChangeToSideMove();

    ksys::act::ai::InlineParamPack params;
    params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
    params.addInt(direction, "RotDir", -1);
    changeChild("横移動", &params);
}

void EnemyRangeKeepMove::changeToBattleStandby() {
    onChangeToBattleStandby();
    resetVibrateCheckers();
    mStandbyTimer.reset();

    ksys::act::ai::InlineParamPack params;
    params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("戦闘待機", &params);
}

// NON_MATCHING: order of the checks in isBurning, order of the stores for RotDir
void EnemyRangeKeepMove::calc_() {
    auto* child = getCurrentChild();

    mLeaveTimer.updateOrReset(isTargetOutOfRange());
    if (mLeaveTimer.value <= 0) {
        setFailed();
        return;
    }

    child->setDynamicParam(getEnemyTargetPos(mActor), "TargetPos");

    if (isCurrentChild("戦闘歩行") || isCurrentChild("戦闘後ずさり") || isCurrentChild("強制後退"))
        updateVibrateCheckers();

    if (mIsWaitingForTargetMove) {
        const auto& target_pos = getEnemyTargetPos(mActor);
        const sead::Vector2f diff{mTargetPos.x - target_pos.x, mTargetPos.z - target_pos.z};
        if (diff.length() > *mNoMoveDist_s)
            mIsWaitingForTargetMove = false;
    }

    if (mIsAvoidingHeatSource) {
        auto* chemical = mActor->getChemicalStuff();
        if (chemical && !chemical->getHeatSource())
            mIsAvoidingHeatSource = false;
    }

    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("強制後退")) {
            if (mLeaveTimer.value <= 0 || isBurning())
                setFailed();
            else if (isTargetTooFar())
                changeToBattleWalk();
            else
                changeToBattleStandby();
        } else if (isCurrentChild("戦闘歩行")) {
            if (getCurrentChild()->isFailed()) {
                setFailed();
                return;
            }

            mBackTimer.updateOrReset(shouldBackAway());
            if (mBackTimer.value <= 0) {
                changeToBattleBackAway();
                return;
            }

            const s8 direction = calcSideMoveDirection();
            if (direction == cSideMoveDirRetreat) {
                mIsAvoidingHeatSource = true;
                changeToForcedRetreat();
            } else if (direction != 0) {
                changeToSideMove(direction);
            } else {
                changeToBattleStandby();
            }
        } else if (isCurrentChild("戦闘後ずさり")) {
            mBackTimer.reset();
            if (mIsAvoidingHeatSource)
                changeToForcedRetreat();
            else if (isTargetTooFar())
                changeToBattleWalk();
            else
                changeToBattleStandby();
        } else if (isCurrentChild("横移動")) {
            if (child->isFailed())
                changeToForcedRetreat();
            else
                changeToBattleStandby();
        } else {
            changeToBattleStandby();
        }
        return;
    }

    if (isCurrentChild("戦闘待機")) {
        mBackTimer.updateOrReset(shouldBackAway());
    } else if (isCurrentChild("戦闘歩行")) {
        mBackTimer.updateOrReset(shouldBackAway());
    } else if (isCurrentChild("横移動")) {
        const s8 direction = calcSideMoveDirection();
        if (sead::Mathi::abs(direction) <= 1)
            child->setDynamicParam(s32(direction), "RotDir");
    }

    if (child->isChangeable()) {
        if (isCurrentChild("強制後退")) {
            if (mLeaveTimer.value <= 0 || mIsWaitingForTargetMove) {
                setFailed();
                return;
            }
            if (isTargetTooFar() && !isBurning())
                changeToBattleWalk();
        } else if (isCurrentChild("戦闘待機")) {
            if (mLeaveTimer.value <= 0) {
                setFailed();
            } else if (!mIsWaitingForTargetMove && (isTargetTooFar() || mStandbyTimer.value <= 0)) {
                changeToBattleWalk();
            } else if (!mIsWaitingForTargetMove && mBackTimer.value <= 0) {
                changeToBattleBackAway();
            } else {
                const s8 direction = calcSideMoveDirection();
                if (direction == cSideMoveDirRetreat) {
                    mIsAvoidingHeatSource = true;
                    changeToForcedRetreat();
                } else if (direction != 0) {
                    changeToSideMove(direction);
                }
            }
        } else if (isCurrentChild("戦闘歩行")) {
            if (mLeaveTimer.value <= 0) {
                setFailed();
            } else if (isVibrating()) {
                mTargetPos = getEnemyTargetPos(mActor);
                mIsWaitingForTargetMove = true;
                changeToBattleStandby();
            }
        } else if (isCurrentChild("横移動")) {
            if (mLeaveTimer.value <= 0)
                setFailed();
            else if (calcSideMoveDirection() == 0)
                changeToBattleStandby();
        } else if (isCurrentChild("戦闘後ずさり")) {
            if (isBackAwayBlocked()) {
                if (mIsAvoidingHeatSource) {
                    changeToForcedRetreat();
                    return;
                }
                mBackTimer.reset();
                changeToBattleStandby();
            } else if (isVibrating()) {
                if (mIsAvoidingHeatSource) {
                    changeToForcedRetreat();
                    return;
                }
                mTargetPos = getEnemyTargetPos(mActor);
                mIsWaitingForTargetMove = true;
                changeToBattleStandby();
            }
        }
    }

    if (isCurrentChild("戦闘待機") && *mIsCheckReachable_s)
        mStandbyTimer.updateOrReset(!canReachTarget());
}

void EnemyRangeKeepMove::updateVibrateCheckers() {
    if (mRefPosVibrateChecker.isValid()) {
        sead::Vector3f pos;
        mActor->getMtx().getTranslation(pos);
        mRefPosVibrateChecker->update(pos);
    }
    if (mRefVelRotVibrateChecker.isValid())
        mRefVelRotVibrateChecker->update(mActor);
}

void EnemyRangeKeepMove::changeToForcedRetreat() {
    onChangeToForcedRetreat();
    mBackTimer.reset();

    ksys::act::ai::InlineParamPack params;
    params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("強制後退", &params);
}

bool EnemyRangeKeepMove::isVibrating() {
    if (mRefPosVibrateChecker.isValid()) {
        const auto* checker = mRefPosVibrateChecker.getValue();
        if (checker->hasStuckTimerEnded() || checker->isHistoryWithinSize(0.05f))
            return true;
    }
    if (mRefVelRotVibrateChecker.isValid() && mRefVelRotVibrateChecker->isVibrating())
        return true;
    return false;
}

bool EnemyRangeKeepMove::isBackAwayBlocked() {
    if (!*mIsCheckBack_s)
        return false;

    sead::Vector3f dir = mActor->getMtx().getTranslation();
    dir -= getEnemyTargetPos(mActor);
    dir.normalize();
    return act::isNavMeshPathBlocked(mActor, dir, 3.0f, nullptr, false, nullptr);
}

bool EnemyRangeKeepMove::canReachTarget() {
    auto* actor = mActor;
    if (!actor)
        return false;
    auto* character = actor->getNavMeshCharacter();
    const f32 radius = character ? character->getRadius() : 0.0f;
    const sead::Vector3f target_pos = getEnemyTargetPos(actor);
    return act::checkNavMeshLineOfSightTo(actor, target_pos, nullptr, radius, 3);
}

void EnemyRangeKeepMove::leave_() {}

bool EnemyRangeKeepMove::isTargetWithinBaseDistance() {
    auto* actor = mActor;
    return getTargetDistance(actor) <
           *mBaseDist_s + act::getWeaponAttackRange(actor, getWeaponIdx());
}

bool EnemyRangeKeepMove::isTargetTooClose() {
    auto* actor = mActor;
    return getTargetDistance(actor) <
           *mBaseDist_s + *mCloseDist_s + act::getWeaponAttackRange(actor, getWeaponIdx());
}

inline bool EnemyRangeKeepMove::isTargetTooFar() {
    auto* actor = mActor;
    return getTargetDistance(actor) >
           *mBaseDist_s + *mFarDist_s + act::getWeaponAttackRange(actor, getWeaponIdx());
}

inline bool EnemyRangeKeepMove::isBurning() const {
    auto* chemical = mActor->getChemicalStuff();
    auto* damage_param = mActor->getParam()->getRes().mDamageParam;
    const bool burnable = damage_param && damage_param->mBurnable.ref();
    return burnable && chemical && chemical->isOnFire();
}

bool EnemyRangeKeepMove::isTargetOutOfRange() {
    auto* actor = mActor;
    return getTargetDistance(actor) >
           *mBaseDist_s + *mOutDist_s + act::getWeaponAttackRange(actor, getWeaponIdx());
}

void EnemyRangeKeepMove::updateSideMoveAngle(f32* angle, f32 weight, const sead::Vector3f& dir,
                                             f32 target_distance, const sead::Matrix34f& mtx,
                                             bool ignore_distance) {
    auto* actor = mActor;
    const sead::Vector3f pos = mtx.getTranslation();
    sead::Vector3f diff = getEnemyTargetPos(actor);
    diff -= pos;
    diff.y = 0;
    const f32 distance = diff.normalize();
    bool is_too_far = distance > target_distance + 1.0f;
    is_too_far &= !ignore_distance;
    if (is_too_far)
        return;

    const f32 diff_angle = std::acos(sead::Mathf::clamp(diff.dot(dir), -0.999f, 0.999f));
    sead::Vector3f cross_product;
    cross_product.setCross(diff, dir);
    const f32 cross = cross_product.y;
    const f32 space_angle = *mSpaceAngle_s;
    if (cross < 0) {
        if (diff_angle > space_angle)
            weight *= sead::Mathf::clamp((diff_angle - space_angle) * -3.0f / space_angle + 1.0f,
                                         0.0f, 1.0f);
        *angle += weight;
    } else {
        if (diff_angle > space_angle)
            weight *= sead::Mathf::clamp((diff_angle - space_angle) * -3.0f / space_angle + 1.0f,
                                         0.0f, 1.0f);
        *angle -= weight;
    }
}

void EnemyRangeKeepMove::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mBackTimeMin_s, "BackTimeMin");
    getStaticParam(&mBackTimeMax_s, "BackTimeMax");
    getStaticParam(&mLeaveTimerMin_s, "LeaveTimerMin");
    getStaticParam(&mLeaveTimerMax_s, "LeaveTimerMax");
    getStaticParam(&mPosVibrateFrame_s, "PosVibrateFrame");
    getStaticParam(&mRotVelVibrateFrame_s, "RotVelVibrateFrame");
    getStaticParam(&mCloseDist_s, "CloseDist");
    getStaticParam(&mFarDist_s, "FarDist");
    getStaticParam(&mOutDist_s, "OutDist");
    getStaticParam(&mBaseDist_s, "BaseDist");
    getStaticParam(&mSpaceDist_s, "SpaceDist");
    getStaticParam(&mSpaceAngle_s, "SpaceAngle");
    getStaticParam(&mNoMoveDist_s, "NoMoveDist");
    getStaticParam(&mIsCheckBack_s, "IsCheckBack");
    getStaticParam(&mIsCheckReachable_s, "IsCheckReachable");
    getAITreeVariable(&mRefPosVibrateCheckerForAI_a, "RefPosVibrateCheckerForAI");
    getAITreeVariable(&mRefVelRotVibrateCheckerforAI_a, "RefVelRotVibrateCheckerforAI");
}

}  // namespace uking::ai
