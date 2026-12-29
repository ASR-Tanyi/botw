#include "Game/Actor/AI/aiLandHumEnemyFindPlayer.h"
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/Damage/actDamageInfoMgr.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectEnemy.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectEnemyLevel.h"

namespace uking::ai {

// NON_MATCHING: the address of mDangerLink is computed too early
LandHumEnemyFindPlayer::LandHumEnemyFindPlayer(const InitArg& arg) : EnemyBaseFindPlayer(arg) {}

LandHumEnemyFindPlayer::~LandHumEnemyFindPlayer() = default;

void LandHumEnemyFindPlayer::enter_(ksys::act::ai::InlineParamPack* params) {
    _1e0 = false;
    if (mActor->get68f() || isEnemyTargetSwimming(mActor, *mNoBurnWaterDepth_s))
        mNoBurnTimer.value = 1.0f;
    else
        mNoBurnTimer.value = 0.0f;
    mIsWeaponBurning = isEquippedWeaponBurning(mActor, getWeaponIdx());

    if (findWeaponChemicalSource()) {
        const bool is_enemy = ksys::act::isEnemyProfile(&mChemicalSourceLink);
        resetLostTimer();
        if (is_enemy)
            changeToChemicalCallAlly();
        else
            changeToWeaponChemicalAttach();
        return;
    }

    EnemyBaseFindPlayer::enter_(params);
}

void LandHumEnemyFindPlayer::leave_() {
    EnemyBaseFindPlayer::leave_();
    act::DamageInfoMgr::instance()->getEnemyNoticeLimitMgr().releaseSlot(mActor);
}

void LandHumEnemyFindPlayer::getChemicalSourcePos(sead::Vector3f* pos) {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&mChemicalSourceLink, &accessor);
    sead::Matrix34f mtx;
    accessor.getChemicalMtxMaybe(&mtx);
    mtx.getTranslation(*pos);
}

void LandHumEnemyFindPlayer::changeToChemicalCallAlly() {
    sead::Vector3f target_pos;
    getChemicalSourcePos(&target_pos);

    ksys::act::ai::InlineParamPack params;
    params.addVec3(target_pos, "TargetPos", -1);
    params.addActor(mChemicalSourceLink, "TargetActor", -1);
    changeChild("ケミカル仲間招来", &params);
}

void LandHumEnemyFindPlayer::changeToWeaponChemicalAttach() {
    sead::Vector3f target_pos;
    getChemicalSourcePos(&target_pos);

    ksys::act::ai::InlineParamPack params;
    params.addVec3(target_pos, "TargetPos", -1);
    params.addActor(mChemicalSourceLink, "TargetActor", -1);
    changeChild("武器ケミカル付与", &params);
}

bool LandHumEnemyFindPlayer::changeToAvoidDangerChild() {
    if (isCurrentChild("危険回避"))
        return false;

    auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
    if (!enemy)
        return false;

    const auto* level = enemy->getParam()->getRes().mGParamList->getEnemyLevel();
    if (!level || !level->mIsKickBomb.ref())
        return false;

    mDangerLink.reset();
    auto* danger = findNearbyExplosives(mActor, true, *mExplosivesAvoidDist_s,
                                        *mExplosivesAvoidSpeed_s, *mExplosivesAvoidAng_s);
    if (!danger->hasProc())
        return false;

    mDangerLink = *danger;
    if (mDangerLink.hasProc()) {
        ksys::act::ai::InlineParamPack params;
        params.addActor(mDangerLink, "TargetActor", -1);
        changeChild("危険回避", &params);
    }
    return true;
}

bool LandHumEnemyFindPlayer::isTargetPlayerClimbingInRange() {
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

void LandHumEnemyFindPlayer::changeToTargetWallCling() {
    mWallClingTimer.value = 15.0f;
    ksys::act::ai::InlineParamPack params;
    params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("対象壁つかまり", &params);
}

bool LandHumEnemyFindPlayer::isLinkedActorBurningOrElectrified() {
    if (!mChemicalSourceLink.hasProcInCalcState())
        return false;

    const bool can_ignite = isEquippedWeaponIgnitable(mActor, getWeaponIdx()) &&
                            !isEquippedWeaponIgnitable(mActor, *mNoChemSearchWpIdx_s);
    const bool can_electrify = isEquippedWeaponElectrifiable(mActor, getWeaponIdx()) &&
                               !isEquippedWeaponElectrifiable(mActor, *mNoChemSearchWpIdx_s);

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&mChemicalSourceLink, &accessor);
    if (can_ignite && accessor.isChemicalObjectBurningMaybe(-1))
        return true;
    if (can_electrify && !(accessor.getChemicalVoltage() < *mVoltage_s))
        return true;
    return false;
}

void LandHumEnemyFindPlayer::updateChildTargetPos() {
    auto* child = getCurrentChild();
    if (!isCurrentChild("ケミカル仲間招来") && !isCurrentChild("武器ケミカル付与")) {
        EnemyBaseFindPlayer::updateChildTargetPos();
        return;
    }

    sead::Vector3f target_pos;
    getChemicalSourcePos(&target_pos);
    child->setDynamicParam(target_pos, "TargetPos");
}

bool LandHumEnemyFindPlayer::isTargetNearScaffold() {
    if (*mNearScaffoldDist_s <= 0.0f)
        return false;

    auto* actor = mActor;
    if (getEnemyTargetStateMaybe(actor) != 3)
        return false;

    const sead::Vector3f target_pos = getEnemyTargetPos(actor);
    const auto& mtx = actor->getMtx();
    return act::getHorizontalDistance(target_pos, mtx.getTranslation()) <= *mNearScaffoldDist_s;
}

void LandHumEnemyFindPlayer::changeToTargetScaffold() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("対象見張り台", &params);
}

bool LandHumEnemyFindPlayer::tryChangeChildInNotice() {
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

bool LandHumEnemyFindPlayer::tryChangeChildInNoticeFallback() {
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

bool LandHumEnemyFindPlayer::tryChangeChildInSurpriseAttack() {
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

bool LandHumEnemyFindPlayer::tryChangeChildInBattle() {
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

bool LandHumEnemyFindPlayer::tryChangeChildInThreaten() {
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

bool LandHumEnemyFindPlayer::shouldEnd() {
    if (*mNearScaffoldDist_s > 0.0f && getEnemyTargetStateMaybe(mActor) == 3)
        return false;
    return EnemyBaseFindPlayer::shouldEnd();
}

void LandHumEnemyFindPlayer::changeToBattle() {
    if (canThrowWeapon()) {
        ksys::act::ai::InlineParamPack params;
        params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
        changeChild("武器投げ", &params);
        return;
    }
    EnemyBaseFindPlayer::changeToBattle();
}

// NON_MATCHING: regalloc
bool LandHumEnemyFindPlayer::canThrowWeapon() {
    if (sead::GlobalRandom::instance()->getS32Range(0, 100) > *mThrowWeaponPer_s)
        return false;

    auto* enemy = sead::DynamicCast<act::Enemy>(mActor);
    auto* target = getEnemyTargetLink(mActor);
    if (!enemy)
        return false;

    const auto* level = enemy->getParam()->getRes().mGParamList->getEnemyLevel();
    if (!level || !level->mIsThrowWeapon.ref())
        return false;

    const s32* life = enemy->getLife();
    const s32 current_life = life ? *life : 1;
    const s32 drop_life = enemy->getParam()->getRes().mGParamList->getEnemy()->mDropLife.ref();
    if (target && current_life <= drop_life && target->hasProc()) {
        const auto& mtx = enemy->getMtx();
        const auto& target_pos = getEnemyTargetPos(enemy);
        const sead::Vector2f diff(mtx(0, 3) - target_pos.x, mtx(2, 3) - target_pos.z);
        if (diff.length() <= *mThrowWeaponDist_s) {
            const s32 type = getEquippedWeaponTypeBySlot(enemy, *mWeaponIdx_s);
            if (type != -1 && type != 4) {
                sead::Vector3f dir;
                enemy->getMtx().getBase(dir, 2);
                if (act::isHorizontalDirWithinAngle(getEnemyTargetPos(enemy),
                                                    enemy->getMtx().getTranslation(), dir,
                                                    sead::Mathf::deg2rad(60.0f))) {
                    return true;
                }
            }
        }
    }
    return false;
}

// NON_MATCHING: a load is hoisted when checking the child, which changes the order of the branches
void LandHumEnemyFindPlayer::calc_() {
    const bool is_weapon_burning = isEquippedWeaponBurning(mActor, getWeaponIdx());
    if (!is_weapon_burning && mIsWeaponBurning)
        mNoBurnTimer.value = 60.0f;
    mIsWeaponBurning = is_weapon_burning;

    if (mNoBurnTimer.value >= 0.0f && !mActor->get68f() &&
        !isEnemyTargetSwimming(mActor, *mNoBurnWaterDepth_s)) {
        mNoBurnTimer.update();
    }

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
        return;
    }

    const bool is_clinging = isCurrentChild("対象壁つかまり");
    const bool is_done = child->isFinished() || child->isFailed();
    if (is_clinging) {
        if (is_done) {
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
        return;
    }

    if (is_done && (isCurrentChild("危険回避") || isCurrentChild("武器投げ") ||
                    isCurrentChild("ケミカル仲間招来") || isCurrentChild("武器ケミカル付与"))) {
        if (child->isFailed() &&
            (isCurrentChild("ケミカル仲間招来") || isCurrentChild("武器ケミカル付与"))) {
            _1e0 = true;
        }

        if (isTargetLost())
            setFailed();
        else if (canAttackTarget())
            changeToBattle();
        else
            changeToNotice();
        act::DamageInfoMgr::instance()->getEnemyNoticeLimitMgr().releaseSlot(mActor);
        return;
    }

    if ((child->isFinished() || child->isFailed()) && isCurrentChild("戦闘")) {
        if (child->isFinished())
            changeToBattle();
        else if (!tryChangeChildInBattle())
            setNoticeTimersAndChangeToNotice();
        return;
    }

    if (child->isChangeable() && isCurrentChild("危険回避"))
        return;

    if (isCurrentChild("武器投げ")) {
        child->setDynamicParam(getEnemyTargetPos(mActor), "TargetPos");
        const sead::Vector3f attention_pos = getEnemyTargetAttentionPos(mActor);
        setBoneControlLookAtPos(mActor, attention_pos);
        return;
    }

    EnemyBaseFindPlayer::calc_();
    if (getCurrentChild() != child || !child->isChangeable())
        return;

    if (isCurrentChild("戦闘") || isCurrentChild("威嚇")) {
        if (changeToAvoidDangerChild())
            return;
        if (isTargetPlayerClimbingInRange()) {
            changeToTargetWallCling();
            return;
        }
    }

    if (isCurrentChild("気づき") || isCurrentChild("戦闘")) {
        if (findWeaponChemicalSource()) {
            if (ksys::act::isEnemyProfile(&mChemicalSourceLink))
                changeToChemicalCallAlly();
            else
                changeToWeaponChemicalAttach();
        }
    } else if (isCurrentChild("ケミカル仲間招来")) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mChemicalSourceLink, &accessor);
        auto* weapon = getEquippedWeaponChecked(mActor, *mWeaponIdx_s);
        if (weapon &&
            (accessor.sub_7100D13654(-1) ||
             accessor.isElectrifiableBy(weapon->getChemicalStuff())) &&
            mChemicalSourceLink.hasProc()) {
            return;
        }

        if (findWeaponChemicalSource()) {
            if (ksys::act::isEnemyProfile(&mChemicalSourceLink))
                child->setDynamicParam(mChemicalSourceLink, "TargetActor");
            else
                changeToWeaponChemicalAttach();
        } else {
            changeToNotice();
            act::DamageInfoMgr::instance()->getEnemyNoticeLimitMgr().releaseSlot(mActor);
        }
    } else if (isCurrentChild("武器ケミカル付与")) {
        if (isLinkedActorBurningOrElectrified()) {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(&mChemicalSourceLink, &accessor);
            if (!accessor.checkFlagBit(0x1d) && !accessor.checkFlagBit(0x1e))
                return;

            if (findWeaponChemicalSource()) {
                if (ksys::act::isEnemyProfile(&mChemicalSourceLink))
                    changeToChemicalCallAlly();
                else
                    child->setDynamicParam(mChemicalSourceLink, "TargetActor");
            } else {
                changeToNotice();
                act::DamageInfoMgr::instance()->getEnemyNoticeLimitMgr().releaseSlot(mActor);
            }
        } else if (findWeaponChemicalSource()) {
            if (ksys::act::isEnemyProfile(&mChemicalSourceLink))
                changeToChemicalCallAlly();
            else
                child->setDynamicParam(mChemicalSourceLink, "TargetActor");
        } else {
            changeToNotice();
            act::DamageInfoMgr::instance()->getEnemyNoticeLimitMgr().releaseSlot(mActor);
        }
    }
}

// NON_MATCHING: the address of mThrowWeaponPer_s is computed too late
void LandHumEnemyFindPlayer::loadParams_() {
    EnemyBaseFindPlayer::loadParams_();
    getStaticParam(&mExplosivesAvoidDist_s, "ExplosivesAvoidDist");
    getStaticParam(&mExplosivesAvoidSpeed_s, "ExplosivesAvoidSpeed");
    getStaticParam(&mExplosivesAvoidAng_s, "ExplosivesAvoidAng");
    getStaticParam(&mChemicalSearchDist_s, "ChemicalSearchDist");
    getStaticParam(&mNoSearchDist_s, "NoSearchDist");
    getStaticParam(&mVoltage_s, "Voltage");
    getStaticParam(&mChemicalActionDist_s, "ChemicalActionDist");
    getStaticParam(&mThrowWeaponPer_s, "ThrowWeaponPer");
    getStaticParam(&mThrowWeaponDist_s, "ThrowWeaponDist");
    getStaticParam(&mNoChemSearchWpIdx_s, "NoChemSearchWpIdx");
    getStaticParam(&mNoBurnWaterDepth_s, "NoBurnWaterDepth");
    getStaticParam(&mNearScaffoldDist_s, "NearScaffoldDist");
    getStaticParam(&mClimbVmin_s, "ClimbVmin");
    getStaticParam(&mClimbVmax_s, "ClimbVmax");
    getStaticParam(&mClimbHmax_s, "ClimbHmax");
}

}  // namespace uking::ai
