#include "Game/Actor/AI/aiSwimEnemyFindPlayer.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

SwimEnemyFindPlayer::SwimEnemyFindPlayer(const InitArg& arg) : EnemyBaseFindPlayer(arg) {}

SwimEnemyFindPlayer::~SwimEnemyFindPlayer() = default;

bool SwimEnemyFindPlayer::init_(sead::Heap* heap) {
    return EnemyBaseFindPlayer::init_(heap);
}

void SwimEnemyFindPlayer::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyBaseFindPlayer::enter_(params);
}

void SwimEnemyFindPlayer::leave_() {
    EnemyBaseFindPlayer::leave_();
}

bool SwimEnemyFindPlayer::canAttackTarget() {
    auto* actor = mActor;
    if (!actor)
        return false;

    const auto& target_pos = getEnemyTargetPos(actor);
    const auto& mtx = actor->getMtx();
    const f32 range = *mAttackRange_s + act::getWeaponAttackRange(actor, *mWeaponIdx_s);
    return act::isPosInConeAndReachable(actor, target_pos, mtx, range, *mAttackVMin_s,
                                        *mAttackVMax_s, sead::Mathf::pi(), 0.8f, 1.2f);
}

bool SwimEnemyFindPlayer::isTargetReachable(bool use_weapon_range) {
    if (!*mIsAbleToLand_s) {
        if (auto* target = getEnemyTargetLink(mActor)) {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(target, &accessor);
            if (accessor.getWaterDepthMaybe() <= 0.0f)
                return false;
        }
    }

    auto* actor = mActor;
    return act::checkNavMeshLineOfSightFromActor(actor, getEnemyTargetPos(actor), nullptr, 3.0f);
}

bool SwimEnemyFindPlayer::isOnImpassableGround() {
    if (!mActor)
        return false;

    auto* character = mActor->getNavMeshCharacter();
    if (character && character->getType() == 13 && character->getMaterial() == 7)
        return false;

    return EnemyBaseFindPlayer::isOnImpassableGround();
}

bool SwimEnemyFindPlayer::isTargetNearScaffold() {
    if (*mNearScaffoldDist_s <= 0.0f)
        return false;

    auto* actor = mActor;
    if (getEnemyTargetStateMaybe(actor) != 3)
        return false;

    const sead::Vector3f target_pos = getEnemyTargetPos(actor);
    const auto& mtx = actor->getMtx();
    return act::getHorizontalDistance(target_pos, mtx.getTranslation()) <= *mNearScaffoldDist_s;
}

bool SwimEnemyFindPlayer::tryChangeChildInNotice() {
    if (isTargetNearScaffold()) {
        changeToTargetScaffold();
        return true;
    }
    if (isTargetPlayerClimbingInRange()) {
        changeToTargetWallCling();
        return true;
    }
    return false;
}

bool SwimEnemyFindPlayer::isTargetPlayerClimbingInRange() {
    if (*mClimbHmax_s < 0.0f)
        return false;

    auto& target = getEnemyTargetLinkOrEmpty(mActor);
    if (!target.hasProc() || !ksys::act::isPlayerProfile(&target))
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&target, &accessor);
    if (act::PlayerBase::isClimbingMaybe(accessor) || act::PlayerBase::isOnLadderMaybe(accessor)) {
        const auto& target_mtx = accessor.getActorMtx();
        const f32 dy = target_mtx(1, 3) - mActor->getMtx()(1, 3);
        if (dy >= *mClimbVmin_s && dy <= *mClimbVmax_s &&
            act::getHorizontalDistance(target_mtx.getTranslation(),
                                       mActor->getMtx().getTranslation()) <= *mClimbHmax_s) {
            return true;
        }
    }
    return false;
}

void SwimEnemyFindPlayer::changeToTargetScaffold() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("対象見張り台", &params);
}

void SwimEnemyFindPlayer::changeToTargetWallCling() {
    mWallClingTimer.value = 15.0f;
    ksys::act::ai::InlineParamPack params;
    params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("対象壁つかまり", &params);
}

bool SwimEnemyFindPlayer::tryChangeChildInNoticeFallback() {
    if (isTargetNearScaffold()) {
        changeToTargetScaffold();
        return true;
    }
    if (isTargetPlayerClimbingInRange()) {
        changeToTargetWallCling();
        return true;
    }
    return false;
}

bool SwimEnemyFindPlayer::tryChangeChildInBattle() {
    if (isTargetNearScaffold()) {
        changeToTargetScaffold();
        return true;
    }
    if (isTargetPlayerClimbingInRange()) {
        changeToTargetWallCling();
        return true;
    }
    if (isOnImpassableGround()) {
        changeToNoNavMesh();
        return true;
    }
    return false;
}

bool SwimEnemyFindPlayer::tryChangeChildInThreaten() {
    if (isTargetNearScaffold()) {
        changeToTargetScaffold();
        return true;
    }
    if (isTargetPlayerClimbingInRange()) {
        changeToTargetWallCling();
        return true;
    }
    return false;
}

/// @return whether the target was clinging to a wall recently.
static bool updateWallClingTimer(act::SimpleTimer* timer, bool is_clinging) {
    if (is_clinging) {
        timer->value = 15.0f;
        return true;
    }

    timer->update();
    if (timer->value < 0.0f)
        timer->value = 0.0f;
    return !(timer->value <= 0.0f);
}

void SwimEnemyFindPlayer::calc_() {
    auto* child = getCurrentChild();
    if (isCurrentChild("対象見張り台")) {
        if (child->isFinished() || child->isFailed()) {
            if (isTargetLost()) {
                setFailed();
            } else if (canAttackTarget()) {
                changeToBattle();
            } else if (*mNearScaffoldDist_s <= 0.0f || getEnemyTargetStateMaybe(mActor) != 3) {
                setFailed();
            } else {
                changeToNotice();
            }
        } else if (child->isChangeable()) {
            updateChildTargetPos();
            if (*mNearScaffoldDist_s <= 0.0f || getEnemyTargetStateMaybe(mActor) != 3) {
                if (isTargetLost())
                    setFailed();
                else if (canAttackTarget())
                    changeToBattle();
                else
                    changeToNotice();
            }
        }
    } else if (isCurrentChild("対象壁つかまり")) {
        if (child->isFinished() || child->isFailed()) {
            if (isTargetLost()) {
                setFailed();
            } else if (canAttackTarget()) {
                changeToBattle();
            } else if (updateWallClingTimer(&mWallClingTimer, isTargetPlayerClimbingInRange())) {
                changeToNotice();
            } else {
                setFailed();
            }
        } else if (child->isChangeable()) {
            updateChildTargetPos();
            if (!updateWallClingTimer(&mWallClingTimer, isTargetPlayerClimbingInRange())) {
                if (isTargetLost())
                    setFailed();
                else if (canAttackTarget())
                    changeToBattle();
                else
                    changeToNotice();
            }
        }
    } else {
        EnemyBaseFindPlayer::calc_();
    }
}

void SwimEnemyFindPlayer::loadParams_() {
    EnemyBaseFindPlayer::loadParams_();
    getStaticParam(&mIsAbleToLand_s, "IsAbleToLand");
    getStaticParam(&mNearScaffoldDist_s, "NearScaffoldDist");
    getStaticParam(&mClimbVmin_s, "ClimbVmin");
    getStaticParam(&mClimbVmax_s, "ClimbVmax");
    getStaticParam(&mClimbHmax_s, "ClimbHmax");
}

}  // namespace uking::ai
