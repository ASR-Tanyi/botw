#include "Game/Actor/AI/aiEnemyBaseFindPlayer.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectEnemy.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectEnemyLevel.h"

namespace uking::ai {

EnemyBaseFindPlayer::EnemyBaseFindPlayer(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

bool EnemyBaseFindPlayer::init_(sead::Heap* heap) {
    resetLostTimer();
    requestEnemyNavSearchControl(mActor);
    return true;
}

void EnemyBaseFindPlayer::resetLostTimer() {
    mLostTimer.setRange(*mLostTimer_s, *mLostTimer_s * 1.1f);
    mLostTimer.reset();
}

bool EnemyBaseFindPlayer::isTargetLost() {
    auto* actor = mActor;
    if (*mLostTimer_s < 0)
        return !hasEnemyTarget(actor);

    const s32 state = getEnemyTargetStateMaybe(actor);
    return !hasEnemyTarget(actor) || isTargetStateLost(state);
}

void EnemyBaseFindPlayer::enter_(ksys::act::ai::InlineParamPack* params) {
    mLastTargetPos = {-100000.0f, 0.0f, 0.0f};
    mNavSearchControl = getEnemyNavSearchControl(mActor);
    if (getEnemyTargetStateMaybe(mActor) != 0)
        resetLostTimer();

    mRestraintTimer.value = -1.0f;
    mRerouteTimer.setRange(*mRetTiredFromTime_s, *mRetTiredFromTime_s);
    mThreatenReturnTimer.setRange(*mRetTiredFromTime_s, *mRetTiredFromTime_s);
    mFindFlags.reset(FindFlag::Restraint);
    mFindFlags.set(FindFlag::ForceFirstAttack);

    if (!hasEnemyTarget(mActor)) {
        changeToNotice();
        return;
    }

    if (mActor->getNavMeshCharacter()) {
        if (isOnImpassableGround()) {
            changeToNoNavMesh();
            return;
        }
        if (canAttackTarget()) {
            changeToBattle();
            return;
        }
    } else {
        if (canAttackTarget())
            changeToBattle();
        else
            changeToNotice();
        return;
    }

    if (getEnemyTargetStateMaybe(mActor) == 1) {
        changeToNotice();
    } else if (!isTargetLost()) {
        mFindFlags.set(FindFlag::_1);
        changeToNotice();
    } else {
        changeToThreaten();
    }
}

void EnemyBaseFindPlayer::changeToNoNavMesh() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("ナビメッシュ無し", &params);
}

void EnemyBaseFindPlayer::changeToNotice() {
    mLostTimer.reset();
    ksys::act::ai::InlineParamPack params;
    params.addVec3(getEnemyNoticePos(mActor), "TargetPos", -1);
    changeChild("気づき", &params);
}

// NON_MATCHING: the operands of a csel are swapped
void EnemyBaseFindPlayer::changeToThreaten() {
    const f32 range = getAttackRange();
    const bool in_range = getEnemyTargetDistance(mActor) <= range;
    mFindFlags.change(FindFlag::_2, in_range ? false : true);

    if (mFindFlags.isOff(FindFlag::Restraint)) {
        mFindFlags.set(FindFlag::Restraint);
        mRestraintTimer.value = *mRestreintTime_s > 0 ? *mRestreintTime_s : 100.0f;
    }

    if (!isCurrentChild("威嚇")) {
        const s32 min_time = *mRerouteTimeMin_s;
        const s32 max_time = *mRerouteTimeMax_s;
        mThreatenTimer.value = sead::GlobalRandom::instance()->getS32Range(min_time, max_time);
        updateThreatenNavGoal();
    }

    mLastTargetPos = getEnemyTargetPos(mActor);

    ksys::act::ai::InlineParamPack params;
    params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("威嚇", &params);
}

void EnemyBaseFindPlayer::leave_() {
    clearBoneControlLookAt(mActor);
    mFindFlags.reset(FindFlag::Restraint);
    if (mNavSearchControl)
        mNavSearchControl->clearPath();
}

// NON_MATCHING: the original does not skip a check for a value that is always false
void EnemyBaseFindPlayer::calc_() {
    if (!(mRerouteTimer.value <= 0.0f))
        mRerouteTimer.update();

    if (!(*mForceFirstAttackDist_s < 0.0f) &&
        getEnemyTargetDistance(mActor) > *mRetForceFirstAttackDist_s) {
        mFindFlags.reset(FindFlag::ForceFirstAttack);
    }

    updateLookAtTarget();

    auto* actor = mActor;
    if (mFindFlags.isOn(FindFlag::Restraint) && *mRestreintTime_s > 0)
        mRestraintTimer.update();

    if (isThreatening() && mThreatenTimer.value > 0.0f)
        mThreatenTimer.update();

    if (getEnemyTargetStateMaybe(mActor) != 5 &&
        ksys::act::isPlayerProfile(getEnemyTargetLink(mActor)) && isEnemyForceTiredLOD(mActor)) {
        if (isCurrentChild("危険回避") || isCurrentChild("気づき")) {
            setFailed();
            return;
        }

        if (isCurrentChild("威嚇") || isCurrentChild("威嚇帰還")) {
            const auto* enemy = mActor->getParam()->getRes().mGParamList->getEnemy();
            if (enemy->mLODLostDist.ref() < 0.0f) {
                const sead::Vector3f pos = actor->getMtx().getTranslation();
                sead::Vector3f home_pos;
                actor->getHomePos(&home_pos);
                const sead::Vector3f diff = pos - home_pos;
                if (diff.y < enemy->mLODLostHeightMin.ref() &&
                    enemy->mLODLostHeightMax.ref() < diff.y) {
                    setFailed();
                    return;
                }
                const f32 max_distance = sead::Mathf::square(enemy->mLODLostDist.ref());
                if (sead::Vector2f(diff.x, diff.z).length() > max_distance) {
                    setFailed();
                    return;
                }
            }
        }
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("戦闘")) {
            if (!tryChangeChildInBattle())
                setNoticeTimersAndChangeToNotice();
            return;
        }

        if (isCurrentChild("不意討ち") || isCurrentChild("速攻")) {
            if (!tryChangeChildInSurpriseAttack()) {
                if (!isTargetLost()) {
                    changeToBattle();
                } else if (getEnemyTargetStateMaybe(mActor) == 1) {
                    resetLostTimer();
                    changeToNotice();
                } else {
                    setFailed();
                }
                return;
            }
        } else if (isCurrentChild("威嚇")) {
            if (isLostTimerOver())
                setFailed();
            else if (mRestraintTimer.value <= 0.0f)
                changeToThreatenReturnChild();
            else if (isTargetReachable(false) || updateThreatenNavGoal())
                changeToNotice();
            else
                changeToThreaten();
            return;
        } else if (isCurrentChild("威嚇帰還")) {
            if (isLostTimerOver()) {
                setFailed();
                return;
            }
            mThreatenReturnTimer.updateOrReset(isTargetReachable(false));
            if (mThreatenReturnTimer.value <= 0.0f || updateThreatenNavGoal())
                changeToNotice();
            else
                setFailed();
        } else if (isCurrentChild("ナビメッシュ無し")) {
            if (isOnImpassableGround()) {
                auto* character = mActor->getNavMeshCharacter();
                if (character && character->getMaterial() != 0x17 && updateThreatenNavGoal())
                    changeToNotice();
                else if (isLostTimerOver())
                    setFailed();
                else
                    changeToNoNavMesh();
                return;
            }

            if (canAttackTarget()) {
                changeToBattle();
            } else if (!isTargetLost()) {
                mFindFlags.set(FindFlag::_1);
                changeToNotice();
            } else {
                changeToThreaten();
            }
            return;
        } else if (child->isFinished()) {
            if (shouldEnd()) {
                setFailed();
                return;
            }
            if (canAttackTarget()) {
                changeToSwiftAttackOrBattle();
                return;
            }
            if (isLostTimerOver()) {
                setFailed();
            } else {
                if (isCurrentChild("気づき") && isOnImpassableGround())
                    changeToNoNavMesh();
                else if (!tryChangeChildInNoticeFallback())
                    changeToThreatenOrReturn();
                return;
            }
        } else {
            if (*mSurpriseAttackPer_s >= 1 && mFindFlags.isOff(FindFlag::_1) &&
                isTargetInSurpriseAttackRange()) {
                if (tryStartSurpriseAttack()) {
                    changeToSurpriseAttackChild();
                    return;
                }
                mFindFlags.set(FindFlag::_1);
                child->setDynamicParam(getEnemyTargetPos(mActor), "TargetPos");
            } else {
                if (isLostTimerOver())
                    setFailed();
                else if (isCurrentChild("気づき") && isOnImpassableGround())
                    changeToNoNavMesh();
                else if (!tryChangeChildInNoticeFallback())
                    changeToThreatenOrReturn();
                return;
            }
        }
    } else if (child->isChangeable()) {
        if (!hasEnemyTarget(mActor)) {
            setFailed();
        } else if (isCurrentChild("威嚇")) {
            if (isLostTimerOver()) {
                setFailed();
            } else if (canThreaten() && !tryChangeChildInThreaten()) {
                if (isOnImpassableGround()) {
                    changeToNoNavMesh();
                    return;
                }

                const bool was_out_of_range = mFindFlags.isOn(FindFlag::_2);
                const f32 range = getAttackRange();
                const f32 distance = getEnemyTargetDistance(mActor);
                if (was_out_of_range) {
                    if (!(distance <= range) &&
                        (updateThreatenNavGoal() || isTargetReachable(false))) {
                        changeToNotice();
                        return;
                    }
                } else if (!(distance <= range)) {
                    changeToNotice();
                    return;
                }

                if (canAttackTarget()) {
                    changeToSwiftAttackOrBattle();
                    return;
                }
                if (mRestraintTimer.value <= 0.0f) {
                    changeToThreatenReturnChild();
                    return;
                }
                if (mThreatenTimer.value <= 0.0f) {
                    if (updateThreatenNavGoal())
                        changeToNotice();
                    return;
                }
            }
        } else if (isCurrentChild("威嚇帰還")) {
            if (isLostTimerOver()) {
                setFailed();
                return;
            }
            if (isOnImpassableGround()) {
                changeToNoNavMesh();
                return;
            }
            mThreatenReturnTimer.updateOrReset(isTargetReachable(false));
            const bool can_reach_target =
                *mIsTryingReturnRestreint_a ? updateThreatenNavGoal() : false;
            if (can_reach_target || mThreatenReturnTimer.value <= 0.0f)
                changeToNotice();
        } else if (isCurrentChild("気づき")) {
            if (isOnImpassableGround()) {
                if (tryChangeChildInNotice())
                    return;
            } else if (!tryForceFirstAttack()) {
                if (mFindFlags.isOff(FindFlag::_1) && isTargetInSurpriseAttackRange()) {
                    const bool started = tryStartSurpriseAttack();
                    mFindFlags.set(FindFlag::_1);
                    if (started) {
                        changeToSurpriseAttackChild();
                        return;
                    }
                } else {
                    if (canAttackTarget()) {
                        changeToSwiftAttackOrBattle();
                        return;
                    }
                    if (tryChangeChildInNotice())
                        return;
                }
            }
        } else if (isCurrentChild("ナビメッシュ無し")) {
            if (isOnImpassableGround()) {
                auto* character = mActor->getNavMeshCharacter();
                if (character && character->getMaterial() != 0x17 && updateThreatenNavGoal()) {
                    changeToNotice();
                    return;
                }
                if (isLostTimerOver()) {
                    setFailed();
                    return;
                }
            } else {
                if (canAttackTarget()) {
                    changeToBattle();
                } else if (!isTargetLost()) {
                    mFindFlags.set(FindFlag::_1);
                    changeToNotice();
                } else {
                    changeToThreatenOrReturn();
                }
                return;
            }
        } else if (isCurrentChild("戦闘")) {
            tryForceFirstAttack();
        }
    }

    updateChildTargetPos();

    if (!isCurrentChild("威嚇") && mFindFlags.isOn(FindFlag::_2)) {
        if (!(mSurpriseAttackTimer.value <= 0.0f)) {
            mSurpriseAttackTimer.update();
        } else {
            mFindFlags.reset(FindFlag::_1);
            mFindFlags.reset(FindFlag::_2);
        }
    }
}

void EnemyBaseFindPlayer::setNoticeTimersAndChangeToNotice() {
    mFindFlags.set(FindFlag::_2);
    const s32 min_time = *mSurpriseAttackTime_s;
    const s32 max_time = min_time + *mSurpriseAttackTimeRand_s;
    mSurpriseAttackTimer.value = sead::GlobalRandom::instance()->getS32Range(min_time, max_time);
    if (isTargetLost())
        resetLostTimer();
    changeToNotice();
}

bool EnemyBaseFindPlayer::isLostTimerOver() {
    if (*mLostTimer_s >= 0) {
        if (mLostTimer.timer.value <= 0.0f)
            return true;
        if (*mLostTimer_s > 0)
            return false;
    }
    return !hasEnemyTarget(mActor);
}

void EnemyBaseFindPlayer::changeToThreatenReturnChild() {
    if (mNavSearchControl)
        mNavSearchControl->sub_7100710F04();
    mRerouteTimer.reset();
    mThreatenReturnTimer.reset();
    mFindFlags.reset(FindFlag::Restraint);

    sead::Vector3f home_pos;
    mActor->getHomePos(&home_pos);

    ksys::act::ai::InlineParamPack params;
    params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
    params.addVec3(home_pos, "CentralPos", -1);
    changeChild("威嚇帰還", &params);
}

bool EnemyBaseFindPlayer::updateThreatenNavGoal() {
    using State = act::NavSearchControl::State;

    auto* actor = mActor;
    if (!actor || !mNavSearchControl)
        return false;

    if (*mNoSearchFromTiredDist_s > 0.0f && isCurrentChild("威嚇")) {
        const auto& target_pos = getEnemyTargetPos(mActor);
        if (sead::Vector2f(mLastTargetPos.x - target_pos.x, mLastTargetPos.z - target_pos.z)
                .length() < *mNoSearchFromTiredDist_s) {
            mNavSearchControl->state = State::None;
            mNavSearchControl->clearPath();
            return false;
        }
        mLastTargetPos = {-100000.0f, 0.0f, 0.0f};
    }

    if (mNavSearchControl->state == State::Found) {
        sead::Vector3f path_end;
        sead::Vector3f goal;
        const bool found = isCurrentChild("威嚇帰還") ? mNavSearchControl->get1ac(&path_end) :
                                                        mNavSearchControl->get1a0(&path_end);
        if (found && mNavSearchControl->getGoal(&goal)) {
            if (*mPathTooLongDist_s > 0.0f) {
                auto* character = mActor->getNavMeshCharacter();
                if (character && character->getRemainingDistance() >= *mPathTooLongDist_s) {
                    mNavSearchControl->state = State::None;
                    mNavSearchControl->clearPath();
                    return false;
                }
            }

            const f32 dy = goal.y - path_end.y;
            if (*mAttackVMin_s <= dy && dy <= *mAttackVMax_s) {
                const f32 dx = goal.x - path_end.x;
                const f32 dz = goal.z - path_end.z;
                if (dx * dx + dz * dz <= getAttackRange())
                    return true;
            }
        }
        mNavSearchControl->state = State::None;
        mNavSearchControl->clearPath();
        return false;
    }

    if (mNavSearchControl->state == State::PartiallyFound) {
        mNavSearchControl->state = State::None;
        mNavSearchControl->clearPath();
        return false;
    }

    const f32 reroute_time = mRerouteTimer.value;
    if (mNavSearchControl->state != State::Requested && reroute_time <= 0.0f) {
        mRerouteTimer.reset();
        mNavSearchControl->requestPath(getEnemyNoticePos(actor));
    }
    return false;
}

bool EnemyBaseFindPlayer::canSwiftAttack() {
    auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
    if (!enemy)
        return false;

    const f32 dy = getEnemyTargetPos(enemy).y - enemy->getMtx()(1, 3);
    if (dy < *mSwiftAttackVMin_s || dy > *mSwiftAttackVMax_s)
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&enemy->getTargetLink(), &accessor);
    if (act::PlayerBase::isLargeDamageActive(accessor))
        return false;

    const auto* level = mActor->getParam()->getRes().mGParamList->getEnemyLevel();
    return level && level->mIsSwiftAttack.ref();
}

void EnemyBaseFindPlayer::changeToSurpriseAttackChild() {
    mFindFlags.reset(FindFlag::Restraint);
    ksys::act::ai::InlineParamPack params;
    params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("不意討ち", &params);
}

void EnemyBaseFindPlayer::changeToBattle() {
    mLostTimer.reset();
    mFindFlags.reset(FindFlag::Restraint);
    ksys::act::ai::InlineParamPack params;
    params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("戦闘", &params);
}

void EnemyBaseFindPlayer::changeToSwiftAttack() {
    mFindFlags.reset(FindFlag::Restraint);
    ksys::act::ai::InlineParamPack params;
    params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
    params.addVec3(getEnemyTargetVelocity(mActor), "TargetVel", -1);
    changeChild("速攻", &params);
}

void EnemyBaseFindPlayer::updateChildTargetPos() {
    auto* child = getCurrentChild();
    if (isCurrentChild("戦闘") || isCurrentChild("不意討ち") || isCurrentChild("速攻")) {
        child->setDynamicParam(getEnemyTargetPos(mActor), "TargetPos");
        return;
    }

    const bool is_notice = isCurrentChild("気づき");
    mLostTimer.updateOrReset(shouldEnd());
    child->setDynamicParam(is_notice ? getEnemyNoticePos(mActor) : getEnemyTargetPos(mActor),
                           "TargetPos");
}

void EnemyBaseFindPlayer::updateLookAtTarget() {
    setBoneControlLookAtEnemyTarget(mActor);
}

f32 EnemyBaseFindPlayer::getAttackRange() {
    return *mAttackRange_s + act::getWeaponAttackRange(mActor, *mWeaponIdx_s);
}

bool EnemyBaseFindPlayer::isTargetStateLost(s32 state) {
    return state != 2 && state != 3 && state != 5;
}

bool EnemyBaseFindPlayer::canAttackTarget() {
    auto* actor = mActor;
    if (!actor)
        return false;

    const auto& target_pos = getEnemyTargetPos(actor);
    return act::isPosInConeAndUnobstructed(target_pos, actor->getMtx(), getAttackRange(),
                                           *mAttackVMin_s, *mAttackVMax_s, sead::Mathf::pi(),
                                           sead::Mathf::maxNumber(), 0.8f) &&
           isTargetReachable(true);
}

bool EnemyBaseFindPlayer::isOnImpassableGround() {
    return !act::isActorOnTraversableNavMesh(mActor);
}

bool EnemyBaseFindPlayer::isTargetReachable(bool use_weapon_range) {
    return canReachPos(getEnemyTargetPos(mActor), use_weapon_range);
}

bool EnemyBaseFindPlayer::isNoticePosReachableMaybe() {
    return canReachPos(getEnemyNoticePos(mActor), false);
}

bool EnemyBaseFindPlayer::canReachPos(const sead::Vector3f& pos, bool use_weapon_range) {
    auto* character = mActor->getNavMeshCharacter();
    f32 radius = character ? character->getRadius() : 0.0f;
    if (use_weapon_range)
        radius += act::getWeaponAttackRange(mActor, *mWeaponIdx_s);

    sead::Vector3f hit_pos;
    return act::checkNavMeshLineOfSightFromActor(mActor, pos, &hit_pos, radius, 3.0f);
}

bool EnemyBaseFindPlayer::shouldEnd() {
    if (act::isEnemyFightingMaybe(mActor, true))
        return false;
    return getEnemyTargetStateMaybe(mActor) != 4;
}

bool EnemyBaseFindPlayer::tryChangeChildInBattle() {
    return false;
}

void EnemyBaseFindPlayer::loadParams_() {
    getStaticParam(&mSurpriseAttackPer_s, "SurpriseAttackPer");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mLostTimer_s, "LostTimer");
    getStaticParam(&mSurpriseAttackTime_s, "SurpriseAttackTime");
    getStaticParam(&mSurpriseAttackTimeRand_s, "SurpriseAttackTimeRand");
    getStaticParam(&mRerouteTimeMin_s, "RerouteTimeMin");
    getStaticParam(&mRerouteTimeMax_s, "RerouteTimeMax");
    getStaticParam(&mRestreintTime_s, "RestreintTime");
    getStaticParam(&mRetTiredFromTime_s, "RetTiredFromTime");
    getStaticParam(&mSurpriseAttackRange_s, "SurpriseAttackRange");
    getStaticParam(&mAttackRange_s, "AttackRange");
    getStaticParam(&mAttackVMin_s, "AttackVMin");
    getStaticParam(&mAttackVMax_s, "AttackVMax");
    getStaticParam(&mSwiftAttackVMin_s, "SwiftAttackVMin");
    getStaticParam(&mSwiftAttackVMax_s, "SwiftAttackVMax");
    getStaticParam(&mRestreintTiredDist_s, "RestreintTiredDist");
    getStaticParam(&mForceFirstAttackDist_s, "ForceFirstAttackDist");
    getStaticParam(&mRetForceFirstAttackDist_s, "RetForceFirstAttackDist");
    getStaticParam(&mPathTooLongDist_s, "PathTooLongDist");
    getStaticParam(&mNoSearchFromTiredDist_s, "NoSearchFromTiredDist");
    getAITreeVariable(&mIsTryingReturnRestreint_a, "IsTryingReturnRestreint");
}

}  // namespace uking::ai
