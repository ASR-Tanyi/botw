#include "Game/Actor/AI/aiEnemyFindHorseRideTarget.h"
#include <random/seadGlobalRandom.h>
#include "Game/Actor/AI/aiActorUtil.h"
#include "Game/Actor/Damage/actDamageInfoMgr.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

EnemyFindHorseRideTarget::EnemyFindHorseRideTarget(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyFindHorseRideTarget::~EnemyFindHorseRideTarget() = default;

bool EnemyFindHorseRideTarget::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void EnemyFindHorseRideTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    const s32 time = *mLostTimer_s;
    mLostTimer.setRange(time, time + 5);
    mLostTimer.reset();
    resetChaseTimer();
    changeToChase();
}

void EnemyFindHorseRideTarget::leave_() {
    ksys::act::ai::Ai::leave_();
}

inline void EnemyFindHorseRideTarget::resetChaseTimer() {
    mChaseTimer.value = s32(*mChaseTime_s + sead::GlobalRandom::instance()->getU32(5));
}

inline void EnemyFindHorseRideTarget::changeToChase() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("追跡", &params);
}

inline void EnemyFindHorseRideTarget::changeToGiveUp() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("追跡諦め", &params);
}

void EnemyFindHorseRideTarget::calc_() {
    setBoneControlLookAtEnemyTarget(mActor);
    mChaseTimer.update();
    if (mFlags.isOn(2)) {
        if (!mSurpriseAttackTimer.hasEnded())
            mSurpriseAttackTimer.update();
        else
            mFlags.reset(3);
    }

    auto* child = getCurrentChild();
    if (!mLostTimer.updateOrReset(
            act::cannotSeeEnemyTarget(mActor, *mLostRange_s, *mLostVMin_s, *mLostVMax_s))) {
        child->setDynamicParam(getEnemyTargetPos(mActor), "TargetPos");
    }

    if (child->isFinished() || child->isFailed()) {
        if (mLostTimer.hasEnded()) {
            setFailed();
        } else if (isCurrentChild("追跡諦め")) {
            if (isTargetSlowAndInAttackRange())
                changeToBattle();
            else
                setFailed();
        } else if (isCurrentChild("戦闘")) {
            changeToChase();
        } else if (isTargetSlowAndInAttackRange()) {
            changeToBattle();
        } else {
            changeToGiveUp();
        }
        return;
    }

    if (!child->isChangeable())
        return;

    if (mLostTimer.hasEnded()) {
        setFailed();
        return;
    }

    if (isCurrentChild("追跡")) {
        if (isTargetSlowAndInAttackRange())
            changeToBattle();
        else if (isTargetInSurpriseAttackRange()) {
            if (!mFlags.isOn(1) && isTargetInSurpriseAttackRange()) {
                if (tryStartSurpriseAttack())
                    changeToSurpriseAttack();
                else
                    mFlags.set(1);
            }
        } else if (!shouldResumeChase() && mChaseTimer.value < 0) {
            changeToGiveUp();
        }
    } else if (isCurrentChild("追跡諦め")) {
        if (isTargetSlowAndInAttackRange()) {
            changeToBattle();
            return;
        }
        if (isTargetInSurpriseAttackRange()) {
            if (!mFlags.isOn(1) && isTargetInSurpriseAttackRange()) {
                if (tryStartSurpriseAttack()) {
                    changeToSurpriseAttack();
                    return;
                }
                mFlags.set(1);
            }
        }
        if (shouldResumeChase()) {
            resetChaseTimer();
            changeToChase();
        }
    }
}

inline bool EnemyFindHorseRideTarget::isTargetSlow() const {
    const auto& velocity = getEnemyTargetVelocity(mActor);
    return sead::Mathf::sqrt(velocity.x * velocity.x + velocity.z * velocity.z) <
           *mAttackTargetSpeed_s;
}

bool EnemyFindHorseRideTarget::isTargetSlowAndInAttackRange() const {
    if (!isTargetSlow())
        return false;
    const auto& target_pos = getEnemyTargetPos(mActor);
    auto* actor = mActor;
    return act::isPosInConeAndUnobstructed(
        target_pos, actor->getMtx(),
        *mAttackRange_s + act::getWeaponAttackRange(actor, *mWeaponIdx_s), *mAttackVMin_s,
        *mAttackVMax_s, sead::Mathf::pi(), sead::Mathf::maxNumber(), 0.8f);
}

inline bool EnemyFindHorseRideTarget::isTargetInSurpriseAttackRange() const {
    return act::isPosInConeAndUnobstructed(getEnemyTargetPos(mActor), mActor->getMtx(),
                                           *mSurpriseAttackRange_s, *mAttackVMin_s, *mAttackVMax_s,
                                           sead::Mathf::pi(), sead::Mathf::maxNumber(), 0.8f);
}

inline bool EnemyFindHorseRideTarget::shouldResumeChase() const {
    if (!isTargetSlow())
        return false;
    const auto& target_pos = getEnemyTargetPos(mActor);
    const auto pos = mActor->getMtx().getTranslation();
    const f32 dx = target_pos.x - pos.x;
    const f32 dz = target_pos.z - pos.z;
    return sead::Mathf::sqrt(dx * dx + dz * dz) <
           *mReChaseDist_s + act::getWeaponAttackRange(mActor, *mWeaponIdx_s);
}

inline void EnemyFindHorseRideTarget::changeToSurpriseAttack() {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("不意討ち", &params);
}

inline bool EnemyFindHorseRideTarget::tryStartSurpriseAttack() {
    return s32(sead::GlobalRandom::instance()->getU32(100)) < *mSurpriseAttackPer_s &&
           act::DamageInfoMgr::instance()->getEnemyNoticeLimitMgr().tryStartAttackInterval(
               mActor, sead::GlobalRandom::instance()->getS32Range(120, 144));
}

void EnemyFindHorseRideTarget::changeToBattle() {
    resetChaseTimer();
    ksys::act::ai::InlineParamPack params;
    params.addVec3(getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("戦闘", &params);
}

void EnemyFindHorseRideTarget::loadParams_() {
    getStaticParam(&mSurpriseAttackPer_s, "SurpriseAttackPer");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mLostTimer_s, "LostTimer");
    getStaticParam(&mChaseTime_s, "ChaseTime");
    getStaticParam(&mSurpriseAttackRange_s, "SurpriseAttackRange");
    getStaticParam(&mAttackRange_s, "AttackRange");
    getStaticParam(&mAttackVMin_s, "AttackVMin");
    getStaticParam(&mAttackVMax_s, "AttackVMax");
    getStaticParam(&mLostVMin_s, "LostVMin");
    getStaticParam(&mLostVMax_s, "LostVMax");
    getStaticParam(&mLostRange_s, "LostRange");
    getStaticParam(&mAttackTargetSpeed_s, "AttackTargetSpeed");
    getStaticParam(&mReChaseDist_s, "ReChaseDist");
}

}  // namespace uking::ai
